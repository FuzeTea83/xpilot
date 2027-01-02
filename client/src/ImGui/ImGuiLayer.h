#pragma once

#include <SDL3/SDL.h>

#include "Events/Event.h"
#include "Events/MouseEvents.h"

class ImGuiLayer
{
public:
    static void Init(SDL_Window* window, SDL_Renderer* renderer);
    static void Shutdown();

    static void BeginFrame();
    static void EndFrame();
    static void OnEvent(Event& event);

    static void SetStyle();

private:
    static SDL_Renderer* s_Renderer;
};
