#pragma once

#include "Event.h"

class MouseMovedEvent : public Event
{
public:
    MouseMovedEvent(float x, float y) : m_MouseX(x), m_MouseY(y) {}

    float GetX() const { return m_MouseX; }
    float GetY() const { return m_MouseY; }

    EVENT_CLASS_TYPE(MouseMoved)

private:
    float m_MouseX, m_MouseY;
};

class MouseScrolledEvent : public Event
{
public:
    MouseScrolledEvent(float xOffset, float yOffset) : m_XOffset(xOffset), m_YOffset(yOffset) {}

    float GetXOffset() const { return m_XOffset; }
    float GetYOffset() const { return m_YOffset; }

    EVENT_CLASS_TYPE(MouseScrolled)

private:
    float m_XOffset, m_YOffset;
};

class MouseButtonPressedEvent : public Event
{
public:
    MouseButtonPressedEvent(uint8_t button) : m_Button(button) {}

    uint8_t GetButton() const { return m_Button; }

    EVENT_CLASS_TYPE(MouseButtonPressed)

private:
    uint8_t m_Button;
};

class MouseButtonReleasedEvent : public Event
{
public:
    MouseButtonReleasedEvent(uint8_t button) : m_Button(button) {}

    uint8_t GetButton() const { return m_Button; }

    EVENT_CLASS_TYPE(MouseButtonReleased)

private:
    uint8_t m_Button;
};
