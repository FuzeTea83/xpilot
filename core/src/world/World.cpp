#include "World.hpp"

#include <algorithm>
#include <random>

#include "entity/Entity.hpp"

World::World(const long seed) : _generated(false)
{
    _seed = seed;
    _chunks = new Chunk[WORLD_SIZE_IN_CHUNKS * WORLD_SIZE_IN_CHUNKS];
}

World::~World() { delete[] _chunks; }

World::World(World &&other) noexcept
    : _seed(other._seed),
      _generated(other._generated),
      _chunks(other._chunks),
      _entities(std::move(other._entities)) { other._chunks = nullptr; }

World &World::operator=(World &&other) noexcept
{
    if (this != &other)
    {
        delete[] _chunks;
        _seed = other._seed;
        _generated = other._generated;
        _chunks = other._chunks;
        _entities = std::move(other._entities);
        other._chunks = nullptr;
    }
    return *this;
}

void World::tick()
{
    for (auto it = _entities.begin(); it != _entities.end(); ++it)
    {
        Entity *entity = *it;
        if (!entity->isRemoved()) { entity->tick(); }
        else
        {
            delete entity;
            it = _entities.erase(it);
        }
    }
}

long World::getSeed() const { return _seed; }

const Chunk &World::getChunk(const uint16_t x, const uint16_t y) const
{
    return _chunks[x + y * WORLD_SIZE_IN_CHUNKS];
}

const Chunk &World::getChunk(const double x, const double y) const
{
    return _chunks[static_cast<size_t>(x / CHUNK_SIZE) + static_cast<size_t>(y / CHUNK_SIZE) * WORLD_SIZE_IN_CHUNKS];
}

void World::generate(const long seed)
{
    _seed = seed;
    generateObstacles();
    _generated = true;
}

std::vector<Entity *> World::getEntities() const { return _entities; }

void World::addEntity(Entity *entity) { _entities.push_back(entity); }

void World::removeEntity(Entity *entity)
{
    const auto it = std::find(_entities.begin(), _entities.end(), entity);
    if (it != _entities.end()) { _entities.erase(it); }
}

glm::dvec2 World::getSpawnPosition() const
{
    // TODO Change and use a random position
    return glm::dvec2(0, 0);
}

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

            _chunks[chunkIndex].obstacles.push_back({.position = glm::u16vec2(obstacleX, obstacleY)});
        }
    }
}
