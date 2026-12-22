#include "EventHandler.h"

#include "Window.h"
#include "Events/WindowEvents.h"

bool EventHandler::OnEvent(void* data, SDL_Event* event)
{
    switch (event->type)
    {
    case SDL_EVENT_WINDOW_CLOSE_REQUESTED:
        {
            Window* window = Window::s_WindowMap[SDL_GetWindowFromID(event->window.windowID)];
            if (window && window->GetEventCallback())
            {
                WindowClosedEvent e;
                e.WindowID = event->window.windowID;
                window->GetEventCallback()(e);
                return false;
            }
            return true;
        }
    default: return true;
    }
}
