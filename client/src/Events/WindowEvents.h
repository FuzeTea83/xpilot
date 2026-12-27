#pragma once

#include "Event.h"

class WindowClosedEvent : public Event
{
public:
    WindowClosedEvent() = default;

    EVENT_CLASS_TYPE(WindowClosed)
};

class WindowResizedEvent : public Event
{
public:
    WindowResizedEvent(uint32_t width, uint32_t height) : m_Width{width}, m_Height{height} {}

    uint32_t GetWidth() const { return m_Width; }
    uint32_t GetHeight() const { return m_Height; }

    EVENT_CLASS_TYPE(WindowResized)

private:
    uint32_t m_Width;
    uint32_t m_Height;
};