#ifndef XPILOT_SERVER_SERVER_PLAYER_HPP
#define XPILOT_SERVER_SERVER_PLAYER_HPP

#include <atomic>
#include <string>

#include "ServerWorld.hpp"
#include "network/protocol/Packet.hpp"
#include "world/entity/Bullet.hpp"
#include "world/entity/Player.hpp"

class ServerPacketListenerImpl;

class ServerPlayer : public Player
{
    std::atomic<bool> _connectionClosed = false;
    ServerPacketListenerImpl *_connection = nullptr;

public:
    ServerPlayer(EntityId id, ServerWorld &world, glm::dvec2 position = glm::dvec2(0.0), double rotation = 0.0);

    ~ServerPlayer() override;

    void tick() override;

    void setConnection(ServerPacketListenerImpl *connection);

    void markConnectionClosed();

    void sendMovement() const;

    void send(Packet &packet, bool flush = true) const;

    void send(Packet &packet, const std::function<void()> &callback) const;

    void disconnect(const std::string &reason) const;

    ServerWorld &getWorld() const override;

    void shoot() override;
};

#endif //XPILOT_SERVER_SERVER_PLAYER_HPP
