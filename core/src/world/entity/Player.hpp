#ifndef XPILOT_CORE_PLAYER_HPP
#define XPILOT_CORE_PLAYER_HPP


#include "Entity.hpp"

class Player : public Entity
{
    constexpr static double SIZE = 2.0;

public:
    Player(const EntityId id, const World &world, const double x = 0.0, const double y = 0.0,
           const double rotation = 0.0)
        : Entity(id, world, x, y, rotation) {}

    EntityType getType() const override { return EntityType::Player; }

    double getSize() const override { return SIZE; }
};

#endif //XPILOT_CORE_PLAYER_HPP
