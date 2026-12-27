#pragma once

#include <memory>
#include <glm/glm.hpp>

#include "SDL3/SDL_render.h"
#include "world/World.hpp"

#define WORLD_VERTICAL_SCALE 100.0f

class WorldRenderer
{
public:
    struct Stats
    {
        uint32_t m_NumObstaclesDrawn = 0;
    };

public:
    WorldRenderer(SDL_Renderer* renderer) : m_Renderer{renderer} {}
    ~WorldRenderer() = default;

    void Render(std::shared_ptr<World> world, const glm::vec2& cameraPosition);

    Stats& GetStats() { return m_Stats; }

    void OnWindowResize(const glm::vec2& screenSize) { m_ScreenSize = screenSize; }

private:
    struct ChunkToRender
    {
        glm::vec2 position;
        const Chunk* chunk;
    };

    std::vector<ChunkToRender> GetChunkToRender(std::shared_ptr<World> world, const glm::vec2& cameraPosition);

private:
    Stats m_Stats{};
    SDL_Renderer* m_Renderer;
    glm::vec2 m_ScreenSize = {1920, 1080};
};
