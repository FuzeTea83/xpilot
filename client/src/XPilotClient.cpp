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

    m_packetProcessor = std::make_unique<PacketProcessor>();
    m_Connection = Connection::connectToServer("127.0.0.1", 5000, *m_packetProcessor);
    m_PacketListener = std::make_unique<ClientPacketListenerImpl>(*this, *m_Connection);
    m_Connection->setPacketListener(m_PacketListener.get());

    m_World = std::make_shared<ClientWorld>(*this, 0xAA); // Test World
    m_PlayerPosition = {1, 1};
}

XPilotClient::~XPilotClient()
{
    ImGuiLayer::Shutdown();
    SDL_Quit();
}

void XPilotClient::Run()
{
    std::chrono::time_point<std::chrono::steady_clock> prev = std::chrono::steady_clock::now();
    double accumulator = 0.0;
    constexpr double deltaTime = 1.0 / XPilot::TICK_RATE;

    while (m_Running.load())
    {
        std::chrono::time_point<std::chrono::steady_clock> now = std::chrono::steady_clock::now();
        double tickTime = std::chrono::duration<double>(now - prev).count();
        prev = now;
        if (tickTime > 0.25) { tickTime = 0.25; }
        accumulator += tickTime;

        while (accumulator >= deltaTime)
        {
            try
            {
                m_Window->OnUpdate();
                Update();
            }
            catch (const std::exception &e) { std::cerr << "Error in engine tick: " << e.what() << std::endl; }
            accumulator -= deltaTime;
        }

        const double alpha = accumulator / deltaTime;

        Render(alpha);

        ImGuiLayer::BeginFrame();
        RenderImGui();
        ImGuiLayer::EndFrame();

        SDL_RenderPresent(m_Renderer);
    }
}

void XPilotClient::Update()
{
    m_packetProcessor->processQueuedPackets();
    if (SDL_GetKeyboardState(nullptr)[SDL_SCANCODE_W]) m_PlayerPosition.y -= XPilot::TICK_RATE * 100;
    if (SDL_GetKeyboardState(nullptr)[SDL_SCANCODE_S]) m_PlayerPosition.y += XPilot::TICK_RATE * 100;
    if (SDL_GetKeyboardState(nullptr)[SDL_SCANCODE_A]) m_PlayerPosition.x -= XPilot::TICK_RATE * 100;
    if (SDL_GetKeyboardState(nullptr)[SDL_SCANCODE_D]) m_PlayerPosition.x += XPilot::TICK_RATE * 100;
    if (m_PlayerPosition.x < 0) m_PlayerPosition.x = 0;
    if (m_PlayerPosition.x > XPilot::WORLD_SIZE) m_PlayerPosition.x = XPilot::WORLD_SIZE;
    if (m_PlayerPosition.y < 0) m_PlayerPosition.y = 0;
    if (m_PlayerPosition.y > XPilot::WORLD_SIZE) m_PlayerPosition.y = XPilot::WORLD_SIZE;
    m_World->tick();
}

void XPilotClient::Render(double alpha)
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

    ImGui::BeginMainMenuBar();
    {
        ImGui::MenuItem("XPilot", 0, false, false);
        if (ImGui::BeginMenu("File"))
        {
            if (ImGui::MenuItem("Fullscreen", 0, m_Window->IsFullscreen())) m_Window->SetFullscreen(
                !m_Window->IsFullscreen());
            ImGui::Separator();
            if (ImGui::MenuItem("Exit", "Alt + F4")) m_Running = false;
            ImGui::EndMenu();
        }
    }
    ImGui::EndMainMenuBar();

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
