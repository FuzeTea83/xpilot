#ifndef XPILOT_CLIENT_CLIENT_PLAYER_HPP
#define XPILOT_CLIENT_CLIENT_PLAYER_HPP

#include <atomic>

#include "world/entity/Player.hpp"

class ClientPacketListenerImpl;

class ClientPlayer : public Player
{
    std::atomic<bool> _connectionClosed = false;
    const ClientPacketListenerImpl &connection;
public:
    ClientPlayer(const ClientPacketListenerImpl &connection, EntityId id, World &world, const glm::dvec2 &position = glm::dvec2(0.0), double rotation = 0.0);

    void tick() override;

    void shoot() override;

    void sendPosition() const;

    void sendClientTickEnd() const;

    void markConnectionClosed();
};

#endif //XPILOT_CLIENT_CLIENT_PLAYER_HPP
