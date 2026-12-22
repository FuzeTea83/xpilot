#include <Window/Window.h>

std::map<SDL_Window*, Window*> Window::s_WindowMap;

Window::Window(const WindowProperties& properties)
{;
    SDL_WindowFlags flags = SDL_WINDOW_RESIZABLE;

    m_Window = SDL_CreateWindow(properties.title.c_str(), properties.width, properties.height, flags);
    m_Renderer = SDL_CreateRenderer(m_Window, nullptr);

    s_WindowMap[m_Window] = this;

    SDL_SetEventFilter(EventHandler::OnEvent, nullptr);
}

Window::~Window()
{
    s_WindowMap.erase(m_Window);

    SDL_DestroyRenderer(m_Renderer);
    SDL_DestroyWindow(m_Window);
}

void Window::OnUpdate()
{
    SDL_Event event;
    while (SDL_PollEvent(&event) != 0);
}

void Window::SetFullscreen(bool fullscreen)
{
    SDL_SetWindowFullscreen(m_Window, fullscreen);
    m_IsFullscreen = fullscreen;
}
