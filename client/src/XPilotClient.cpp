#include "XPilotClient.h"

#define NB_BIND_FN(fn) [this](auto&&... args) -> decltype(auto) { return this->fn(std::forward<decltype(args)>(args)...); }

XPilotClient* XPilotClient::s_Instance = nullptr;

XPilotClient::XPilotClient(const std::vector<std::string>& args)
{
    s_Instance = this;

    SDL_Init(SDL_INIT_VIDEO);

    m_Window = std::make_shared<Window>(Window::WindowProperties{800, 600, "XPilot"});
    m_Window->SetEventCallback(NB_BIND_FN(OnEvent));

    m_Renderer = m_Window->GetRenderer();
}

void XPilotClient::Run()
{
    while (m_Running)
    {
        m_Window->OnUpdate();

        Render();
    }
}

void XPilotClient::Render()
{
    SDL_SetRenderDrawColor(m_Renderer, 0, 0, 0, 255);
    SDL_RenderClear(m_Renderer);
    SDL_RenderPresent(m_Renderer);
}

void XPilotClient::OnEvent(Event& event)
{
    EventDispatcher dispatcher(event);
    dispatcher.Dispatch<WindowClosedEvent>(NB_BIND_FN(OnWindowClosedEvent));
}

bool XPilotClient::OnWindowClosedEvent(WindowClosedEvent& event)
{
    m_Running = false;
    return true;
}
