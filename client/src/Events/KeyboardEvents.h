#pragma once

#include "Event.h"

class KeyPressedEvent : public Event
{
public:
    KeyPressedEvent(SDL_Scancode scancode, SDL_Keycode keycode, SDL_Keymod mod) : m_Scancode(scancode), m_Keycode(keycode), m_Mod(mod) {}

    SDL_Scancode GetScancode() const { return m_Scancode; }
    SDL_Keycode GetKeycode() const { return m_Keycode; }
    SDL_Keymod GetMod() const { return m_Mod; }

    EVENT_CLASS_TYPE(KeyPressed)

private:
    SDL_Scancode m_Scancode;
    SDL_Keycode m_Keycode;
    SDL_Keymod m_Mod;
};

class KeyReleasedEvent : public Event
{
public:
    KeyReleasedEvent(SDL_Scancode scancode, SDL_Keycode keycode, SDL_Keymod mod) : m_Scancode(scancode), m_Keycode(keycode), m_Mod(mod) {}

    SDL_Scancode GetScancode() const { return m_Scancode; }
    SDL_Keycode GetKeycode() const { return m_Keycode; }
    SDL_Keymod GetMod() const { return m_Mod; }

    EVENT_CLASS_TYPE(KeyReleased)

private:
    SDL_Scancode m_Scancode;
    SDL_Keycode m_Keycode;
    SDL_Keymod m_Mod;
};

class CharacterTypedEvent : public Event
{
public:
    CharacterTypedEvent(char character) : m_Character(character) {}

    char GetCharacter() const { return m_Character; }

    EVENT_CLASS_TYPE(CharacterTyped)

private:
    char m_Character;
};