#include "World.hpp"

#include <random>

void World::generateObstacles() const
{
    std::mt19937 gen(_seed);
    std::uniform_int_distribution dist(0, CHUNK_SIZE - 1);

    constexpr uint16_t averageObstaclesPerChunk = OBSTACLE_COUNT / CHUNK_COUNT;

    for (uint16_t chunkIndex = 0; chunkIndex < CHUNK_COUNT; chunkIndex++)
    {
        for (uint32_t i = 0; i < averageObstaclesPerChunk; ++i)
        {
            const uint16_t obstacleX = chunkIndex % CHUNK_SIZE + dist(gen) % CHUNK_SIZE;
            const uint16_t obstacleY = chunkIndex / CHUNK_SIZE * CHUNK_SIZE + (dist(gen) % CHUNK_SIZE);

            _chunks[chunkIndex].push_back({obstacleX, obstacleY});
        }
    }
}

World::World(const long seed)
    : _seed(seed),
      _chunks(new Chunk[WORLD_SIZE_IN_CHUNKS * WORLD_SIZE_IN_CHUNKS]) {}

World::~World() { delete[] _chunks; }

std::vector<GameObject *> World::getGameObjects() const { return _gameObjects; }

World::World(World &&other) noexcept
    : _seed(other._seed),
      _chunks(other._chunks),
      _gameObjects(std::move(other._gameObjects)) { other._chunks = nullptr; }

World &World::operator=(World &&other) noexcept
{
    if (this != &other)
    {
        delete[] _chunks;
        _chunks = other._chunks;
        _gameObjects = std::move(other._gameObjects);
        other._chunks = nullptr;
    }
    return *this;
}

long World::getSeed() const { return _seed; }

const Chunk &World::getChunk(const uint16_t x, const uint16_t y) const { return _chunks[x * WORLD_SIZE_IN_CHUNKS + y]; }

const Chunk &World::getChunk(const double x, const double y) const
{
    return _chunks[static_cast<size_t>(x / CHUNK_SIZE) * WORLD_SIZE_IN_CHUNKS
                   + static_cast<size_t>(y / CHUNK_SIZE)];
}
