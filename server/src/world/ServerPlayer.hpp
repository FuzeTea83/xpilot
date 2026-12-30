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
public:
    ServerPacketListenerImpl *connection = nullptr;

    ServerPlayer(EntityId id, ServerWorld &world, glm::dvec2 position = glm::dvec2(0.0), double rotation = 0.0);

    ~ServerPlayer() override;

    void tick() override;

    void markConnectionClosed() { _connectionClosed.store(true); }

    void send(Packet &packet, const std::function<void()> &callback = nullptr) const;

    void disconnect(const std::string &reason) const;

    ServerWorld &getServerWorld() const { return dynamic_cast<ServerWorld &>(getWorld()); }

    void shoot() override;
};

#endif //XPILOT_SERVER_SERVER_PLAYER_HPP
