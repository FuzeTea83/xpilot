#include "World.hpp"

#include <algorithm>
#include <cmath>
#include <random>
#include <stdexcept>

#include "XPilotEngine.hpp"
#include "entity/Entity.hpp"

World::World(XPilotEngine &engine, const long seed)
    : _engine(&engine), _seed(seed), _generated(false), _chunks(new Chunk[CHUNK_COUNT])
{
    for (uint32_t index = 0; index < CHUNK_COUNT; ++index)
    {
        _chunks[index].position.x = static_cast<uint16_t>(index % WORLD_SIZE_IN_CHUNKS);
        _chunks[index].position.y = static_cast<uint16_t>(index / WORLD_SIZE_IN_CHUNKS);
    }
}

World::~World()
{
    for (const Entity *entity: _entities) { delete entity; }
    delete[] _chunks;
}

World::World(World &&other) noexcept
    : _engine(other._engine),
      _seed(other._seed),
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
        _engine = other._engine;
        _entities = std::move(other._entities);
        other._chunks = nullptr;
    }
    return *this;
}

XPilotEngine &World::getEngine() const
{
    return *_engine;
}

void World::tick()
{
    for (auto it = _entities.begin(); it != _entities.end();)
    {
        Entity *entity = *it;
        if (entity->isRemoved())
        {
            delete entity;
            it = _entities.erase(it);
        }
        else
        {
            entity->tick();
            ++it;
        }
    }
}

Entity* World::getEntity(EntityId id)
{
    const auto it = std::find_if(_entities.begin(), _entities.end(), [id](const Entity *e) { return e->getId() == id; });
    return it != _entities.end() ? *it : nullptr;
}

long World::getSeed() const { return _seed; }

const Chunk &World::getChunk(const uint16_t x, const uint16_t y) const
{
    if (x >= WORLD_SIZE_IN_CHUNKS || y >= WORLD_SIZE_IN_CHUNKS)
    {
        throw std::out_of_range("Chunk coordinates out of bounds");
    }
    return _chunks[x + y * WORLD_SIZE_IN_CHUNKS];
}

const Chunk &World::getChunk(const double x, const double y) const
{
    if (!std::isfinite(x) || !std::isfinite(y) || x < 0 || y < 0 || x >= WORLD_SIZE || y >= WORLD_SIZE)
    {
        throw std::out_of_range("World coordinates out of bounds");
    }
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
    if (std::find(_entities.begin(), _entities.end(), entity) != _entities.end()) { entity->remove(); }
}

glm::dvec2 World::getSpawnPosition() const
{
    // TODO Change and use a random position
    return glm::dvec2(0, 0);
}

void World::generateObstacles() const
{
    std::mt19937 gen(_seed);
    std::uniform_int_distribution<uint16_t> dist(0, CHUNK_SIZE - 1);

    constexpr uint32_t baseCount = OBSTACLE_COUNT / CHUNK_COUNT;
    constexpr uint32_t remainder = OBSTACLE_COUNT % CHUNK_COUNT;

    for (uint32_t chunkIndex = 0; chunkIndex < CHUNK_COUNT; ++chunkIndex)
    {
        const uint32_t chunkX = chunkIndex % WORLD_SIZE_IN_CHUNKS;
        const uint32_t chunkY = chunkIndex / WORLD_SIZE_IN_CHUNKS;
        const uint32_t count = baseCount + (chunkIndex < remainder ? 1 : 0);
        _chunks[chunkIndex].obstacles.clear();

        for (uint32_t i = 0; i < count; ++i)
        {
            const uint16_t obstacleX = static_cast<uint16_t>(chunkX * CHUNK_SIZE + dist(gen));
            const uint16_t obstacleY = static_cast<uint16_t>(chunkY * CHUNK_SIZE + dist(gen));

            _chunks[chunkIndex].obstacles.push_back({.position = glm::u16vec2(obstacleX, obstacleY)});
        }
    }
}
