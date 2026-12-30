#ifndef XPILOT_CORE_WORLD_HPP
#define XPILOT_CORE_WORLD_HPP

#include <cstdint>
#include <vector>
#include <glm/glm.hpp>

#define CHUNK_SIZE 32
#define WORLD_SIZE_IN_CHUNKS 128
#define CHUNK_COUNT (WORLD_SIZE_IN_CHUNKS * WORLD_SIZE_IN_CHUNKS)
#define WORLD_SIZE (CHUNK_SIZE * WORLD_SIZE_IN_CHUNKS)
#define OBSTACLE_COUNT 5000000
#define OBSTACLE_SIZE 1

class Entity;
class XPilotEngine;

struct Obstacle
{
    glm::u16vec2 position;
};

struct Chunk
{
    glm::u16vec2 position;
    std::vector<Obstacle> obstacles;

    bool operator<(const Chunk &o) const
    {
        return position.x < o.position.x || (position.x == o.position.x && position.y < o.position.y);
    }
};

class World
{
    XPilotEngine *_engine;
    long _seed;
    bool _generated;
    Chunk *_chunks;
    std::vector<Entity *> _entities;

public:
    explicit World(XPilotEngine &engine, long seed = 0);

    virtual ~World();

    World(const World &) = delete;

    World &operator=(const World &) = delete;

    World(World &&other) noexcept;

    World &operator=(World &&other) noexcept;

    virtual XPilotEngine &getEngine() const;

    void tick();

    long getSeed() const;

    const Chunk &getChunk(uint16_t x, uint16_t y) const;

    const Chunk &getChunk(double x, double y) const;

    bool isGenerated() const { return _generated; }

    void generate(long seed);

    std::vector<Entity *> getEntities() const;

    virtual void addEntity(Entity *entity);

    virtual void removeEntity(Entity *entity);

    glm::dvec2 getSpawnPosition() const;

private:
    void generateObstacles() const;
};

#endif //XPILOT_CORE_WORLD_HPP
