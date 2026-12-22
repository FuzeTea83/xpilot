#pragma once

#include <memory>
#include <string>
#include <vector>

#include "Events/WindowEvents.h"
#include "Window/Window.h"

class XPilotClient
{
public:
    XPilotClient(const std::vector<std::string>& args);
    ~XPilotClient();

    void Run();
    void Render();
    void RenderImGui();
    void OnEvent(Event& event);

    bool OnWindowClosedEvent(WindowClosedEvent& event);

    static XPilotClient* Get() { return s_Instance; }

private:
    bool m_Running = true;

    std::shared_ptr<Window> m_Window;
    SDL_Renderer* m_Renderer = nullptr;

    static XPilotClient* s_Instance;
};
