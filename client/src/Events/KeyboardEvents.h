#pragma once

class KeyPressedEvent : public Event
{
public:
    KeyPressedEvent(uint32_t scancode, uint32_t keycode) : m_Scancode(scancode), m_Keycode(keycode) {}

    uint32_t GetScancode() const { return m_Scancode; }
    uint32_t GetKeycode() const { return m_Keycode; }

    EVENT_CLASS_TYPE(KeyPressed)

private:
    uint32_t m_Scancode;
    uint32_t m_Keycode;
};

class KeyReleasedEvent : public Event
{
public:
    KeyReleasedEvent(SDL_Scancode scancode, SDL_Keycode keycode) : m_Scancode(scancode), m_Keycode(keycode) {}

    SDL_Scancode GetScancode() const { return m_Scancode; }
    SDL_Keycode GetKeycode() const { return m_Keycode; }

    EVENT_CLASS_TYPE(KeyReleased)

private:
    SDL_Scancode m_Scancode;
    SDL_Keycode m_Keycode;
};