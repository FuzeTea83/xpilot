#pragma once

#include <atomic>
#include <chrono>
#include <memory>
#include <string>
#include <vector>
#include <glm/glm.hpp>

#include "Events/WindowEvents.h"
#include "Renderer/WorldRenderer.h"
#include "Window/Window.h"
#include "world/World.hpp"

class XPilotClient
{
public:
    XPilotClient(const std::vector<std::string>& args);
    ~XPilotClient();

    void Run();
    void Update(float deltaTime);
    void Render(double alpha);
    void RenderImGui();
    void OnEvent(Event& event);

    bool OnWindowClosedEvent(WindowClosedEvent& event);
    bool OnWindowResizeEvent(WindowResizedEvent& event);

    static XPilotClient* Get() { return s_Instance; }

private:
    std::atomic<bool> m_Running{true};

    std::chrono::steady_clock::time_point m_LastFrameTime = std::chrono::steady_clock::now();

    std::shared_ptr<Window> m_Window;
    SDL_Renderer* m_Renderer = nullptr;

    std::shared_ptr<World> m_World;
    glm::vec2 m_PlayerPosition = glm::vec2(0.0f, 0.0f);
    std::unique_ptr<WorldRenderer> m_WorldRenderer;

    static XPilotClient* s_Instance;
};
