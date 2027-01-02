#pragma once

#include <cstdint>
#include <functional>
#include <string>

#include "SDL3/SDL_events.h"

enum class EventType
{
    WindowClosed, WindowResized,
    MouseMoved, MouseScrolled, MouseButtonPressed, MouseButtonReleased,
    KeyPressed, KeyReleased, CharacterTyped
};

#define EVENT_CLASS_TYPE(type) static EventType GetStaticType() { return EventType::type; } \
                            virtual EventType GetEventType() const override { return GetStaticType(); } \
                            virtual std::string GetName() const override { return #type; }

class Event
{
    friend class EventDispatcher;

public:
    virtual ~Event() = default;

    virtual EventType GetEventType() const = 0;
    virtual std::string GetName() const = 0;

public:
    bool Handled = false;
    uint32_t WindowID = 0;
    SDL_Event* SDLEvent = nullptr;
};

class EventDispatcher
{
    template <typename T>
    using EventFn = std::function<bool(T&)>;

public:
    EventDispatcher(Event& event) : m_Event(event) {}

    template <typename T>
    void Dispatch(EventFn<T> func)
    {
        if (m_Event.GetEventType() == T::GetStaticType())
        {
            m_Event.Handled = func(*static_cast<T*>(&m_Event));
        }
    }

private:
    Event& m_Event;
};