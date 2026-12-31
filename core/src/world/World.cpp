#include "World.hpp"

#include <algorithm>
#include <cmath>
#include <random>
#include <stdexcept>

#include "SharedConstants.hpp"
#include "entity/Entity.hpp"

World::World(const long seed)
    : _seed(seed), _generated(false), _chunks(new Chunk[XPilot::CHUNK_COUNT])
{
    for (uint32_t index = 0; index < XPilot::CHUNK_COUNT; ++index)
    {
        _chunks[index].position.x = static_cast<uint16_t>(index % XPilot::WORLD_SIZE_IN_CHUNKS);
        _chunks[index].position.y = static_cast<uint16_t>(index / XPilot::WORLD_SIZE_IN_CHUNKS);
    }
}

World::~World()
{
    for (const Entity *entity: _entities) { delete entity; }
    delete[] _chunks;
}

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

Entity *World::getEntity(EntityId id)
{
    const auto it = std::find_if(_entities.begin(), _entities.end(),
                                 [id](const Entity *e) { return e->getId() == id; });
    return it != _entities.end() ? *it : nullptr;
}

long World::getSeed() const { return _seed; }

const Chunk &World::getChunk(const uint16_t x, const uint16_t y) const
{
    if (x >= XPilot::WORLD_SIZE_IN_CHUNKS || y >= XPilot::WORLD_SIZE_IN_CHUNKS)
    {
        throw std::out_of_range("Chunk coordinates out of bounds");
    }
    return _chunks[x + y * XPilot::WORLD_SIZE_IN_CHUNKS];
}

const Chunk &World::getChunk(const double x, const double y) const
{
    if (!std::isfinite(x) || !std::isfinite(y) || x < 0 || y < 0 || x >= XPilot::WORLD_SIZE || y >= XPilot::WORLD_SIZE)
    {
        throw std::out_of_range("World coordinates out of bounds");
    }
    return _chunks[static_cast<size_t>(x / XPilot::CHUNK_SIZE) + static_cast<size_t>(y / XPilot::CHUNK_SIZE) *
                   XPilot::WORLD_SIZE_IN_CHUNKS];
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
    std::uniform_int_distribution<uint16_t> dist(0, XPilot::CHUNK_SIZE - 1);

    constexpr uint32_t baseCount = XPilot::OBSTACLE_COUNT / XPilot::CHUNK_COUNT;
    constexpr uint32_t remainder = XPilot::OBSTACLE_COUNT % XPilot::CHUNK_COUNT;

    for (uint32_t chunkIndex = 0; chunkIndex < XPilot::CHUNK_COUNT; ++chunkIndex)
    {
        const uint32_t chunkX = chunkIndex % XPilot::WORLD_SIZE_IN_CHUNKS;
        const uint32_t chunkY = chunkIndex / XPilot::WORLD_SIZE_IN_CHUNKS;
        const uint32_t count = baseCount + (chunkIndex < remainder ? 1 : 0);
        _chunks[chunkIndex].obstacles.clear();

        for (uint32_t i = 0; i < count; ++i)
        {
            const uint16_t obstacleX = static_cast<uint16_t>(chunkX * XPilot::CHUNK_SIZE + dist(gen));
            const uint16_t obstacleY = static_cast<uint16_t>(chunkY * XPilot::CHUNK_SIZE + dist(gen));

            _chunks[chunkIndex].obstacles.push_back({.position = glm::u16vec2(obstacleX, obstacleY)});
        }
    }
}
