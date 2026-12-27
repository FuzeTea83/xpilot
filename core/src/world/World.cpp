#include "World.hpp"

#include <random>

void World::generateObstacles() const
{
    std::mt19937 gen(_seed);
    std::uniform_int_distribution dist(0, CHUNK_SIZE);

    constexpr uint32_t baseCount = OBSTACLE_COUNT / CHUNK_COUNT;
    constexpr uint32_t remainder = OBSTACLE_COUNT % CHUNK_COUNT;

    for (uint32_t chunkIndex = 0; chunkIndex < CHUNK_COUNT; ++chunkIndex)
    {
        const uint32_t chunkX = chunkIndex % WORLD_SIZE_IN_CHUNKS;
        const uint32_t chunkY = chunkIndex / WORLD_SIZE_IN_CHUNKS;
        const uint32_t count = baseCount + (chunkIndex < remainder ? 1 : 0);

        for (uint32_t i = 0; i < count; ++i)
        {
            const uint16_t obstacleX = chunkX + dist(gen);
            const uint16_t obstacleY = chunkY + dist(gen);

            _chunks[chunkIndex].push_back({static_cast<uint16_t>(obstacleX), static_cast<uint16_t>(obstacleY)});
        }
    }
}

World::World(const long seed)
    : _seed(seed),
      _chunks(new Chunk[WORLD_SIZE_IN_CHUNKS * WORLD_SIZE_IN_CHUNKS])
{
    generateObstacles();
}

World::~World() { delete[] _chunks; }

std::vector<Entity *> World::getEntities() const { return _entities; }

World::World(World &&other) noexcept
    : _seed(other._seed),
      _chunks(other._chunks),
      _entities(std::move(other._entities)) { other._chunks = nullptr; }

World &World::operator=(World &&other) noexcept
{
    if (this != &other)
    {
        delete[] _chunks;
        _chunks = other._chunks;
        _entities = std::move(other._entities);
        other._chunks = nullptr;
    }
    return *this;
}

long World::getSeed() const { return _seed; }

const Chunk &World::getChunk(const uint16_t x, const uint16_t y) const { return _chunks[x + y * WORLD_SIZE_IN_CHUNKS]; }

const Chunk &World::getChunk(const double x, const double y) const
{
    return _chunks[static_cast<size_t>(x / CHUNK_SIZE) + static_cast<size_t>(y / CHUNK_SIZE) * WORLD_SIZE_IN_CHUNKS];
}
