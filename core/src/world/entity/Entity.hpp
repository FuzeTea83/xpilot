#ifndef XPILOT_CORE_ENTITY_HPP
#define XPILOT_CORE_ENTITY_HPP

#include <cmath>

#include "EntityType.hpp"
#include "world/World.hpp"

using EntityId = uint16_t;

class Entity
{
    EntityId _id;
    const World &_world;
    double _x;
    double _y;
    double _rotation;
    double _vx = 0.0;
    double _vy = 0.0;
    bool removed = false;

public:
    Entity(const EntityId id, const World &world, const double x = 0.0, const double y = 0.0,
               const double rotation = 0.0)
        : _id(id), _world(world), _x(x), _y(y), _rotation(rotation) {}

    virtual ~Entity() = default;

    EntityId getId() const { return _id; }

    virtual EntityType getType() const = 0;

    double getX() const { return _x; }

    double getY() const { return _y; }

    double getVx() const { return _vx; }

    double getRotation() const { return _rotation; }

    double getVy() const { return _vy; }

    virtual double getSize() const = 0;

    const World &getWorld() const { return _world; }

    void setX(const double x) { _x = std::fmod(x, WORLD_SIZE); }

    void setY(const double y) { _y = std::fmod(y, WORLD_SIZE); }

    void setVx(const double vx) { _vx = vx; }

    void setVy(const double vy) { _vy = vy; }

    void move(const double dx, const double dy)
    {
        _x = std::fmod(_x + dx, WORLD_SIZE);
        _y = std::fmod(_y + dy, WORLD_SIZE);
    }

    void addVelocity(const double dvx, const double dvy)
    {
        _vx += dvx;
        _vy += dvy;
    }

    void rotate(const double rotation) { _rotation = std::fmod(_rotation + rotation, 360.0); }

    void setRotation(const double rotation) { _rotation = std::fmod(rotation, 360.0); }

    void remove() { removed = true; }

    bool isRemoved() const { return removed; }
};

#endif //XPILOT_CORE_ENTITY_HPP
