#ifndef XPILOT_CORE_PLAYER_HPP
#define XPILOT_CORE_PLAYER_HPP


#include "GameObject.hpp"

class Player : public GameObject
{
    constexpr static double SIZE = 2.0;

public:
    Player(const GameObjectId id, const World &world, const double x = 0.0, const double y = 0.0,
           const double rotation = 0.0)
        : GameObject(id, world, x, y, rotation) {}

    double getSize() const override { return SIZE; }
};

#endif //XPILOT_CORE_PLAYER_HPP
