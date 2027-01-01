#ifndef XPILOT_CORE_WORLD_HPP
#define XPILOT_CORE_WORLD_HPP

#include <cstdint>
#include <vector>
#include <glm/glm.hpp>

#include "Chunk.hpp"
#include "entity/Entity.hpp"

class Entity;

class World
{
    long _seed;
    bool _generated;
    Chunk *_chunks;
    std::vector<Entity *> _entities;

public:
    explicit World(long seed = 0);

    virtual ~World();

    World(const World &) = delete;

    World &operator=(const World &) = delete;

    World(World &&other) noexcept;

    World &operator=(World &&other) noexcept;

    void tick();

    Entity* getEntity(EntityId id);

    long getSeed() const;

    const Chunk &getChunk(int x, int y) const;

    const Chunk &getChunk(double x, double y) const;

    bool isGenerated() const { return _generated; }

    void generate(long seed);

    std::vector<Entity *> getEntities() const;

    virtual void addEntity(Entity *entity);

    virtual void removeEntity(Entity *entity);

    glm::dvec2 getSpawnPosition() const;

    virtual void onEntityRemove(Entity *entity);

private:
    void generateObstacles() const;
};

#endif //XPILOT_CORE_WORLD_HPP
