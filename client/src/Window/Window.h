#pragma once

#include <functional>
#include <map>
#include <string>
#include <SDL3/SDL.h>

#include "EventHandler.h"
#include "Events/Event.h"

class Window
{
public:
    struct WindowProperties
    {
        int width;
        int height;
        std::string title;
    };

    Window(const WindowProperties& properties);
    ~Window();

    void OnUpdate();

    SDL_Renderer* GetRenderer() const { return m_Renderer; }
    std::function<void(Event&)> GetEventCallback() const { return m_EventCallback; }
    void SetEventCallback(const std::function<void(Event&)>& callback) { m_EventCallback = callback; }
    SDL_Window* GetSDLWindow() const { return m_Window; }

    bool IsFullscreen() const { return m_IsFullscreen; }
    void SetFullscreen(bool fullscreen);

private:
    SDL_Window* m_Window;
    SDL_Renderer* m_Renderer;

    bool m_IsFullscreen = false;

    std::function<void(Event&)> m_EventCallback;

    friend class EventHandler;

    static std::map<SDL_Window*, Window*> s_WindowMap;
};
