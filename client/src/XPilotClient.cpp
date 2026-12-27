#include "XPilotClient.h"

#include <imgui.h>

#include "ImGui/ImGuiLayer.h"

#define BIND_FN(fn) [this](auto&&... args) -> decltype(auto) { return this->fn(std::forward<decltype(args)>(args)...); }

XPilotClient* XPilotClient::s_Instance = nullptr;

XPilotClient::XPilotClient(const std::vector<std::string>& args)
{
    s_Instance = this;

    SDL_Init(SDL_INIT_VIDEO);

    m_Window = std::make_shared<Window>(Window::WindowProperties{1920, 1080, "XPilot"});
    m_Window->SetEventCallback(BIND_FN(OnEvent));

    m_Renderer = m_Window->GetRenderer();
    SDL_SetRenderVSync(m_Renderer, true);
    m_WorldRenderer = std::make_unique<WorldRenderer>(m_Renderer);

    ImGuiLayer::Init(m_Window->GetSDLWindow(), m_Renderer);

    m_World = std::make_shared<World>(0xAA); // Test World
    m_PlayerPosition = {1, 1};
}

XPilotClient::~XPilotClient()
{
    ImGuiLayer::Shutdown();
    SDL_Quit();
}

void XPilotClient::Run()
{
    while (m_Running)
    {
        std::chrono::steady_clock::time_point currentTime = std::chrono::steady_clock::now();
        float deltaTime = std::chrono::duration<float>(currentTime - m_LastFrameTime).count();
        m_LastFrameTime = currentTime;

        m_Window->OnUpdate();

        Update(deltaTime);
        Render();

        ImGuiLayer::BeginFrame();
        RenderImGui();
        ImGuiLayer::EndFrame();

        SDL_RenderPresent(m_Renderer);
    }
}

void XPilotClient::Update(float deltaTime)
{
    if (SDL_GetKeyboardState(nullptr)[SDL_SCANCODE_W]) m_PlayerPosition.y -= deltaTime * 100;
    if (SDL_GetKeyboardState(nullptr)[SDL_SCANCODE_S]) m_PlayerPosition.y += deltaTime * 100;
    if (SDL_GetKeyboardState(nullptr)[SDL_SCANCODE_A]) m_PlayerPosition.x -= deltaTime * 100;
    if (SDL_GetKeyboardState(nullptr)[SDL_SCANCODE_D]) m_PlayerPosition.x += deltaTime * 100;
    if (m_PlayerPosition.x < 0) m_PlayerPosition.x = 0;
    if (m_PlayerPosition.x > WORLD_SIZE) m_PlayerPosition.x = WORLD_SIZE;
    if (m_PlayerPosition.y < 0) m_PlayerPosition.y = 0;
    if (m_PlayerPosition.y > WORLD_SIZE) m_PlayerPosition.y = WORLD_SIZE;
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
    ImGuiIO& io = ImGui::GetIO();

    ImGui::BeginMainMenuBar();
    {
        ImGui::MenuItem("XPilot", 0, false, false);
        if (ImGui::BeginMenu("File"))
        {
            if (ImGui::MenuItem("Fullscreen", 0, m_Window->IsFullscreen())) m_Window->SetFullscreen(!m_Window->IsFullscreen());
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

void XPilotClient::OnEvent(Event& event)
{
    EventDispatcher dispatcher(event);
    dispatcher.Dispatch<WindowClosedEvent>(BIND_FN(OnWindowClosedEvent));
    dispatcher.Dispatch<WindowResizedEvent>(BIND_FN(OnWindowResizeEvent));

    ImGuiLayer::OnEvent(event);
}

bool XPilotClient::OnWindowClosedEvent(WindowClosedEvent& event)
{
    m_Running = false;
    return true;
}

bool XPilotClient::OnWindowResizeEvent(WindowResizedEvent& event)
{
    m_WorldRenderer->OnWindowResize({event.GetWidth(), event.GetHeight()});
    return true;
}
