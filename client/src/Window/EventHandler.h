#pragma once

#include "SDL3/SDL_events.h"

class EventHandler
{
public:
    static bool OnEvent(void* data, SDL_Event* event);
};
