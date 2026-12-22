#include <Window/Window.h>

std::map<SDL_Window*, Window*> Window::s_WindowMap;

Window::Window(const WindowProperties& properties)
{;
    m_Window = SDL_CreateWindow(properties.title.c_str(), properties.width, properties.height, 0);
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
