#pragma once

#include <atomic>
#include <chrono>
#include <memory>
#include <string>
#include <vector>
#include <glm/glm.hpp>

#include "Events/WindowEvents.h"
#include "network/Connection.hpp"
#include "Renderer/WorldRenderer.h"
#include "Window/Window.h"
#include "world/ClientPlayer.hpp"

class ClientWorld;

class XPilotClient
{
public:
    XPilotClient(const std::vector<std::string>& args);
    ~XPilotClient();

    void Run();
    void Update(double deltaTime);
    void Render();
    void RenderImGui();
    void OnEvent(Event& event);

    bool OnWindowClosedEvent(WindowClosedEvent& event);
    bool OnWindowResizeEvent(WindowResizedEvent& event);

    ClientWorld &getWorld() const;

    static XPilotClient* Get() { return s_Instance; }

private:
    bool m_Running{true};
    bool m_ConnectToWindowOpen{false};

    std::chrono::steady_clock::time_point m_LastFrameTime = std::chrono::steady_clock::now();

    std::shared_ptr<Window> m_Window;
    SDL_Renderer* m_Renderer = nullptr;

    std::shared_ptr<ClientWorld> m_World;
    std::unique_ptr<PacketProcessor> m_packetProcessor;
    std::unique_ptr<Connection> m_Connection;
    std::unique_ptr<ClientPacketListenerImpl> m_PacketListener;
    glm::vec2 m_PlayerPosition = glm::vec2(0.0f, 0.0f);
    std::unique_ptr<WorldRenderer> m_WorldRenderer;

    static XPilotClient* s_Instance;
};
