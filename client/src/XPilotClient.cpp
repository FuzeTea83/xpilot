#include "XPilotClient.h"

#include <imgui.h>
#include <iostream>

#include "SharedConstants.hpp"
#include "ImGui/ImGuiLayer.h"
#include "network/ClientPacketListenerImpl.hpp"
#include "world/ClientWorld.hpp"

#define BIND_FN(fn) [this](auto&&... args) -> decltype(auto) { return this->fn(std::forward<decltype(args)>(args)...); }

XPilotClient *XPilotClient::s_Instance = nullptr;

XPilotClient::XPilotClient(const std::vector<std::string> &args)
{
    s_Instance = this;

    SDL_Init(SDL_INIT_VIDEO);

    m_Window = std::make_shared<Window>(Window::WindowProperties{1920, 1080, "XPilot"});
    m_Window->SetEventCallback(BIND_FN(OnEvent));

    m_Renderer = m_Window->GetRenderer();
    SDL_SetRenderVSync(m_Renderer, true);
    m_WorldRenderer = std::make_unique<WorldRenderer>(m_Renderer);

    ImGuiLayer::Init(m_Window->GetSDLWindow(), m_Renderer);

    m_World = std::make_shared<ClientWorld>(*this, 0xAA); // Test World
    m_PlayerPosition = {0, 0};
}

XPilotClient::~XPilotClient()
{
    m_Connection.reset();

    ImGuiLayer::Shutdown();
    SDL_Quit();
}

void XPilotClient::Run()
{
    std::chrono::time_point<std::chrono::steady_clock> prev = std::chrono::steady_clock::now();

    while (m_Running)
    {
        std::chrono::time_point<std::chrono::steady_clock> now = std::chrono::steady_clock::now();
        double deltaTime = std::chrono::duration<double>(now - prev).count();
        prev = now;

        try
        {
            m_Window->OnUpdate();
            Update(deltaTime);
        }
        catch (const std::exception &e) { std::cerr << "Error in engine tick: " << e.what() << std::endl; }

        Render();

        ImGuiLayer::BeginFrame();
        RenderImGui();
        ImGuiLayer::EndFrame();

        SDL_RenderPresent(m_Renderer);
    }
}

void XPilotClient::Update(double deltaTime)
{
    if (m_packetProcessor) m_packetProcessor->processQueuedPackets();

    if (SDL_GetKeyboardState(nullptr)[SDL_SCANCODE_W]) m_PlayerPosition.y -= deltaTime * 100;
    if (SDL_GetKeyboardState(nullptr)[SDL_SCANCODE_S]) m_PlayerPosition.y += deltaTime * 100;
    if (SDL_GetKeyboardState(nullptr)[SDL_SCANCODE_A]) m_PlayerPosition.x -= deltaTime * 100;
    if (SDL_GetKeyboardState(nullptr)[SDL_SCANCODE_D]) m_PlayerPosition.x += deltaTime * 100;
    if (m_PlayerPosition.x < 0) m_PlayerPosition.x = 0;
    if (m_PlayerPosition.x > XPilot::WORLD_SIZE) m_PlayerPosition.x = XPilot::WORLD_SIZE;
    if (m_PlayerPosition.y < 0) m_PlayerPosition.y = 0;
    if (m_PlayerPosition.y > XPilot::WORLD_SIZE) m_PlayerPosition.y = XPilot::WORLD_SIZE;

    m_World->tick();
}

void XPilotClient::Render()
{
    SDL_SetRenderDrawColor(m_Renderer, 0, 0, 0, 255);
    SDL_RenderClear(m_Renderer);

    //SDL_SetRenderDrawColor(m_Renderer, 255, 0, 0, 255);
    //SDL_FRect rect = {0.5, 0.5, 500, 500};
    //SDL_RenderFillRect(m_Renderer, &rect);

    m_WorldRenderer->Render(m_World, m_PlayerPosition);
}

void XPilotClient::RenderImGui()
{
    ImGuiIO &io = ImGui::GetIO();
    static auto serverAddress = new char[256];
    static uint32_t serverPort = 0;

    ImGui::BeginMainMenuBar();
    {
        ImGui::MenuItem("XPilot", 0, false, false);
        if (ImGui::BeginMenu("File"))
        {
            if (ImGui::MenuItem("Connect to local server", 0, m_Connection && !m_Connection->isDisconnected(), !m_Connection || m_Connection->isDisconnected()))
            {
                try
                {
                    m_packetProcessor = std::make_unique<PacketProcessor>();
                    m_Connection = Connection::connectToServer("127.0.0.1", 5000, *m_packetProcessor);
                    m_PacketListener = std::make_unique<ClientPacketListenerImpl>(*this, *m_Connection);
                    m_Connection->setPacketListener(m_PacketListener.get());
                }
                catch (const std::exception& e)
                {
                    std::cerr << "Error connecting to server: " << e.what() << std::endl;
                }
            }
            if (ImGui::MenuItem("Connect...", 0, m_Connection && !m_Connection->isDisconnected(), !m_Connection || m_Connection->isDisconnected()))
            {
                serverAddress[0] = '\0';
                serverPort = 0;
                m_ConnectToWindowOpen = true;
            }
            if (ImGui::MenuItem("Disconnect", 0, false, m_Connection && !m_Connection->isDisconnected()))
            {
                m_Connection->disconnect();
                m_World.reset();
                m_World = std::make_shared<ClientWorld>(*this, 0xAA);
            }
            if (ImGui::MenuItem("Fullscreen", 0, m_Window->IsFullscreen())) m_Window->SetFullscreen(
                !m_Window->IsFullscreen());
            ImGui::Separator();
            if (ImGui::MenuItem("Exit", "Alt + F4")) m_Running = false;
            ImGui::EndMenu();
        }
    }
    ImGui::EndMainMenuBar();

    if (m_ConnectToWindowOpen)
    {
        ImGui::Begin("ConnectTo", &m_ConnectToWindowOpen);

        ImGui::InputText("Server address", serverAddress, 256);

        ImGui::InputScalar("Server port", ImGuiDataType_U32, &serverPort);

        if (ImGui::Button("Connect"))
        {
            try
            {
                m_packetProcessor = std::make_unique<PacketProcessor>();
                m_Connection = Connection::connectToServer(serverAddress, serverPort, *m_packetProcessor);
                m_PacketListener = std::make_unique<ClientPacketListenerImpl>(*this, *m_Connection);
                m_Connection->setPacketListener(m_PacketListener.get());
            }
            catch (const std::exception& e)
            {
                std::cerr << "Error connecting to server: " << e.what() << std::endl;
            }
            m_ConnectToWindowOpen = false;
        }

        ImGui::End();
    }

    ImGui::Begin("XPilot Client");
    {
        ImGui::Text("Frametime: %.3f ms", io.DeltaTime * 1000);
        ImGui::Text("Framerate: %.1f FPS", io.Framerate);
        ImGui::Separator();
        ImGui::Text("Obstacles drawn: %d", m_WorldRenderer->GetStats().m_NumObstaclesDrawn);
    }
    ImGui::End();
}

void XPilotClient::OnEvent(Event &event)
{
    EventDispatcher dispatcher(event);
    dispatcher.Dispatch<WindowClosedEvent>(BIND_FN(OnWindowClosedEvent));
    dispatcher.Dispatch<WindowResizedEvent>(BIND_FN(OnWindowResizeEvent));

    ImGuiLayer::OnEvent(event);
}

bool XPilotClient::OnWindowClosedEvent(WindowClosedEvent &event)
{
    m_Running = false;
    return true;
}

bool XPilotClient::OnWindowResizeEvent(WindowResizedEvent &event)
{
    m_WorldRenderer->OnWindowResize({event.GetWidth(), event.GetHeight()});
    return true;
}

ClientWorld &XPilotClient::getWorld() const { return *m_World; }
