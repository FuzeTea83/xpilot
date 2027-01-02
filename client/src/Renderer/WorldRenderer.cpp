#include "WorldRenderer.h"

#include "SharedConstants.hpp"

void WorldRenderer::Render(std::shared_ptr<World> world, const glm::vec2& cameraPosition)
{
    m_Stats.m_NumObstaclesDrawn = 0;
    float screenObstacleSize = m_ScreenSize.y / WORLD_VERTICAL_SCALE;

    SDL_SetRenderDrawColor(m_Renderer, 128, 128, 0, 255);

    auto chunksToRender = GetChunkToRender(world, cameraPosition);

    for (auto chunk : chunksToRender)
    {
        for (const Obstacle& obstacle : chunk.chunk->obstacles)
        {
            glm::vec2 obstaclePosition = {obstacle.position.x + chunk.position.x * XPilot::CHUNK_SIZE, obstacle.position.y + chunk.position.y * XPilot::CHUNK_SIZE};
            //glm::vec2 obstaclePosition = {obstacle.position.x, obstacle.position.y};
            glm::vec2 obstacleRelativePosition = obstaclePosition - cameraPosition;
            glm::vec2 screenPos = {obstacleRelativePosition.x * screenObstacleSize + m_ScreenSize.x / 2, obstacleRelativePosition.y * screenObstacleSize + m_ScreenSize.y / 2};

            SDL_FRect frect = {screenPos.x, screenPos.y, screenObstacleSize, screenObstacleSize};
            SDL_RenderFillRect(m_Renderer, &frect);
            m_Stats.m_NumObstaclesDrawn++;
        }
    }
}

std::vector<WorldRenderer::ChunkToRender> WorldRenderer::GetChunkToRender(std::shared_ptr<World> world, const glm::vec2& cameraPosition)
{
    std::vector<ChunkToRender> chunksToRender;
    ChunkToRender chunkToRender{};
    chunkToRender.chunk = &world->getChunk(cameraPosition.x, cameraPosition.y);
    chunkToRender.position = {static_cast<int>(cameraPosition.x / XPilot::CHUNK_SIZE), static_cast<int>(cameraPosition.y / XPilot::CHUNK_SIZE)};
    chunksToRender.push_back(chunkToRender);
    if (cameraPosition.y - XPilot::CHUNK_SIZE >= 0)
    {
        if (cameraPosition.x - XPilot::CHUNK_SIZE >= 0)
        {
            chunkToRender = ChunkToRender{};
            chunkToRender.chunk = &world->getChunk(cameraPosition.x - XPilot::CHUNK_SIZE, cameraPosition.y - XPilot::CHUNK_SIZE);
            chunkToRender.position = {static_cast<int>(cameraPosition.x / XPilot::CHUNK_SIZE) - 1, static_cast<int>(cameraPosition.y / XPilot::CHUNK_SIZE) - 1};
            chunksToRender.push_back(chunkToRender);
        }
        chunkToRender = ChunkToRender{};
        chunkToRender.chunk = &world->getChunk(cameraPosition.x, cameraPosition.y - XPilot::CHUNK_SIZE);
        chunkToRender.position = {static_cast<int>(cameraPosition.x / XPilot::CHUNK_SIZE), static_cast<int>(cameraPosition.y / XPilot::CHUNK_SIZE) - 1};
        chunksToRender.push_back(chunkToRender);
        if (cameraPosition.x + XPilot::CHUNK_SIZE < XPilot::WORLD_SIZE)
        {
            chunkToRender = ChunkToRender{};
            chunkToRender.chunk = &world->getChunk(cameraPosition.x + XPilot::CHUNK_SIZE, cameraPosition.y - XPilot::CHUNK_SIZE);
            chunkToRender.position = {static_cast<int>(cameraPosition.x / XPilot::CHUNK_SIZE) + 1, static_cast<int>(cameraPosition.y / XPilot::CHUNK_SIZE) - 1};
            chunksToRender.push_back(chunkToRender);
        }
    }
    if (cameraPosition.x - XPilot::CHUNK_SIZE >= 0)
    {
        chunkToRender = ChunkToRender{};
        chunkToRender.chunk = &world->getChunk(cameraPosition.x - XPilot::CHUNK_SIZE, cameraPosition.y);
        chunkToRender.position = {static_cast<int>(cameraPosition.x / XPilot::CHUNK_SIZE) - 1, static_cast<int>(cameraPosition.y / XPilot::CHUNK_SIZE)};
        chunksToRender.push_back(chunkToRender);
    }
    if (cameraPosition.x + XPilot::CHUNK_SIZE < XPilot::WORLD_SIZE)
    {
        chunkToRender = ChunkToRender{};
        chunkToRender.chunk = &world->getChunk(cameraPosition.x + XPilot::CHUNK_SIZE, cameraPosition.y);
        chunkToRender.position = {static_cast<int>(cameraPosition.x / XPilot::CHUNK_SIZE) + 1, static_cast<int>(cameraPosition.y / XPilot::CHUNK_SIZE)};
        chunksToRender.push_back(chunkToRender);
    }
    if (cameraPosition.y + XPilot::CHUNK_SIZE < XPilot::WORLD_SIZE)
    {
        if (cameraPosition.x - XPilot::CHUNK_SIZE >= 0)
        {
            chunkToRender = ChunkToRender{};
            chunkToRender.chunk = &world->getChunk(cameraPosition.x - XPilot::CHUNK_SIZE, cameraPosition.y + XPilot::CHUNK_SIZE);
            chunkToRender.position = {static_cast<int>(cameraPosition.x / XPilot::CHUNK_SIZE) - 1, static_cast<int>(cameraPosition.y / XPilot::CHUNK_SIZE) + 1};
            chunksToRender.push_back(chunkToRender);
        }
        chunkToRender = ChunkToRender{};
        chunkToRender.chunk = &world->getChunk(cameraPosition.x, cameraPosition.y + XPilot::CHUNK_SIZE);
        chunkToRender.position = {static_cast<int>(cameraPosition.x / XPilot::CHUNK_SIZE), static_cast<int>(cameraPosition.y / XPilot::CHUNK_SIZE) + 1};
        chunksToRender.push_back(chunkToRender);
        if (cameraPosition.x + XPilot::CHUNK_SIZE < XPilot::WORLD_SIZE)
        {
            chunkToRender = ChunkToRender{};
            chunkToRender.chunk = &world->getChunk(cameraPosition.x + XPilot::CHUNK_SIZE, cameraPosition.y + XPilot::CHUNK_SIZE);
            chunkToRender.position = {static_cast<int>(cameraPosition.x / XPilot::CHUNK_SIZE) + 1, static_cast<int>(cameraPosition.y / XPilot::CHUNK_SIZE) + 1};
            chunksToRender.push_back(chunkToRender);
        }
    }
    return chunksToRender;
}
