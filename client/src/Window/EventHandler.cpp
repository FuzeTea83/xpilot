#include "EventHandler.h"

#include <imgui_impl_sdl3.h>

#include "Window.h"
#include "Events/KeyboardEvents.h"
#include "Events/MouseEvents.h"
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
                e.SDLEvent = event;
                window->GetEventCallback()(e);
                return false;
            }
            return true;
        }

    case SDL_EVENT_WINDOW_RESIZED:
        {
            Window* window = Window::s_WindowMap[SDL_GetWindowFromID(event->window.windowID)];
            if (window && window->GetEventCallback())
            {
                WindowResizedEvent e(event->window.data1, event->window.data2);
                e.WindowID = event->window.windowID;
                e.SDLEvent = event;
                window->GetEventCallback()(e);
                return false;
            }
            return true;
        }

    case SDL_EVENT_MOUSE_MOTION:
        {
            Window* window = Window::s_WindowMap[SDL_GetWindowFromID(event->motion.windowID)];
            if (window && window->GetEventCallback())
            {
                MouseMovedEvent e(event->motion.x, event->motion.y);
                e.WindowID = event->motion.windowID;
                e.SDLEvent = event;
                window->GetEventCallback()(e);
                return false;
            }
            return true;
        }

    case SDL_EVENT_MOUSE_WHEEL:
        {
            Window* window = Window::s_WindowMap[SDL_GetWindowFromID(event->wheel.windowID)];
            if (window && window->GetEventCallback())
            {
                MouseScrolledEvent e(event->wheel.x, event->wheel.y);
                e.WindowID = event->wheel.windowID;
                e.SDLEvent = event;
                window->GetEventCallback()(e);
                return false;
            }
            return true;
        }

    case SDL_EVENT_MOUSE_BUTTON_DOWN:
        {
            Window* window = Window::s_WindowMap[SDL_GetWindowFromID(event->button.windowID)];
            if (window && window->GetEventCallback())
            {
                MouseButtonPressedEvent e(event->button.button);
                e.WindowID = event->button.windowID;
                e.SDLEvent = event;
                window->GetEventCallback()(e);
                return false;
            }
            return true;
        }

    case SDL_EVENT_MOUSE_BUTTON_UP:
        {
            Window* window = Window::s_WindowMap[SDL_GetWindowFromID(event->button.windowID)];
            if (window && window->GetEventCallback())
            {
                MouseButtonReleasedEvent e(event->button.button);
                e.WindowID = event->button.windowID;
                e.SDLEvent = event;
                window->GetEventCallback()(e);
                return false;
            }
            return true;
        }

    case SDL_EVENT_KEY_DOWN:
        {
            Window* window = Window::s_WindowMap[SDL_GetWindowFromID(event->key.windowID)];
            if (window && window->GetEventCallback())
            {
                KeyPressedEvent e(event->key.scancode, event->key.key, event->key.mod);
                e.WindowID = event->key.windowID;
                e.SDLEvent = event;
                window->GetEventCallback()(e);
                return false;
            }
            return true;
        }

    case SDL_EVENT_KEY_UP:
        {
            Window* window = Window::s_WindowMap[SDL_GetWindowFromID(event->key.windowID)];
            if (window && window->GetEventCallback())
            {
                KeyReleasedEvent e(event->key.scancode, event->key.key, event->key.mod);
                e.WindowID = event->key.windowID;
                e.SDLEvent = event;
                window->GetEventCallback()(e);
                return false;
            }
            return true;
        }

    case SDL_EVENT_TEXT_INPUT:
        {
            Window* window = Window::s_WindowMap[SDL_GetWindowFromID(event->text.windowID)];
            if (window && window->GetEventCallback())
            {
                CharacterTypedEvent e(*event->text.text);
                e.WindowID = event->text.windowID;
                e.SDLEvent = event;
                window->GetEventCallback()(e);
                return false;
            }
            return true;
        }

    default: return true;
    }
}
