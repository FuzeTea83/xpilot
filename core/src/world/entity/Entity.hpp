#ifndef XPILOT_CORE_ENTITY_HPP
#define XPILOT_CORE_ENTITY_HPP

#include <glm/glm.hpp>

#include "EntityType.hpp"
#include "world/Chunk.hpp"
#include "world/Obstacle.hpp"

class World;

using EntityId = uint16_t;

class Entity
{
    bool removed = false;
    World &_world;
    const EntityId _id;
    const EntityType _type;
    const double _radius;
    const double _diameter;

public:
    uint32_t tickCount = 0;
    glm::dvec2 position;
    glm::dvec2 oldPosition;
    glm::dvec2 velocity;
    double oldRotation = 0;
    double rotation;

    Entity(EntityId id, World &world, EntityType type, double radius, glm::dvec2 position = glm::dvec2(), double rotation = 0.0);

    virtual ~Entity() = default;

    EntityId getId() const;

    EntityType getType() const;

    double getRadius() const;

    double getDiameter() const;

    virtual World &getWorld() const;

    virtual void tick();

    double getRotationToRadians() const;

    void remove();

    bool isRemoved() const;

    bool isCollidingObstacle(const Obstacle &o) const;

    bool isCollidingEntity(const Entity &other) const;

    std::vector<const Chunk *> *getOverlappingChunks() const;

    void correctPositionInWorld();
};

#endif //XPILOT_CORE_ENTITY_HPP
