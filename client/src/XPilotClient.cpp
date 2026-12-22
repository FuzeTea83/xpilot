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

    ImGuiLayer::Init(m_Window->GetSDLWindow(), m_Renderer);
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
        m_Window->OnUpdate();

        Render();

        ImGuiLayer::BeginFrame();
        RenderImGui();
        ImGuiLayer::EndFrame();

        SDL_RenderPresent(m_Renderer);
    }
}

void XPilotClient::Render()
{
    SDL_SetRenderDrawColor(m_Renderer, 0, 0, 0, 255);
    SDL_RenderClear(m_Renderer);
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
        ImGui::Text("Hello, world!");
        ImGui::Text("Frametime: %.3f ms", io.DeltaTime * 1000);
        ImGui::Text("Framerate: %.1f FPS", io.Framerate);
    }
    ImGui::End();
}

void XPilotClient::OnEvent(Event& event)
{
    EventDispatcher dispatcher(event);
    dispatcher.Dispatch<WindowClosedEvent>(BIND_FN(OnWindowClosedEvent));

    ImGuiLayer::OnEvent(event);
}

bool XPilotClient::OnWindowClosedEvent(WindowClosedEvent& event)
{
    m_Running = false;
    return true;
}
