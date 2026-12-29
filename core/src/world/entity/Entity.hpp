#ifndef XPILOT_CORE_ENTITY_HPP
#define XPILOT_CORE_ENTITY_HPP

#include <glm/glm.hpp>

#include "EntityType.hpp"
#include "world/World.hpp"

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
    glm::dvec2 position;
    glm::dvec2 oldPosition;
    glm::dvec2 velocity;
    double rotation;

    Entity(const EntityId id, World &world, const EntityType type, const double radius,
           const glm::dvec2 position = glm::dvec2(),
           const double rotation = 0.0)
        : _world(world), _id(id), _type(type), _radius(radius), _diameter(2.0 * radius), position(position),
          rotation(rotation) {}

    virtual ~Entity() = default;

    EntityId getId() const { return _id; }

    EntityType getType() const { return _type; }

    double getRadius() const { return _radius; }

    double getDiameter() const { return _diameter; }

    World &getWorld() const { return _world; }

    virtual void tick()
    {
        fitRotationToBounds();
        fitPositionToWorldBounds();
        oldPosition = position;
        resolveAllObstacleCollision();
    }

    void remove() { removed = true; }

    bool isRemoved() const { return removed; }

private:
    void fitPositionToWorldBounds();

    void fitRotationToBounds();

    void resolveAllObstacleCollision();

    bool isColliding(const Obstacle &o) const;

    bool resolveObstacleCollision(const Obstacle &o);
};

#endif //XPILOT_CORE_ENTITY_HPP
