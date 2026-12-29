#ifndef XPILOT_SERVER_SERVER_PLAYER_HPP
#define XPILOT_SERVER_SERVER_PLAYER_HPP

#include <string>

#include "ServerWorld.hpp"
#include "network/protocol/Packet.hpp"
#include "world/entity/Bullet.hpp"
#include "world/entity/Player.hpp"

class ServerPacketListenerImpl;

class ServerPlayer : public Player
{
public:
    ServerPacketListenerImpl *connection = nullptr;

    ServerPlayer(EntityId id, ServerWorld &world, glm::dvec2 position = glm::dvec2(0.0), double rotation = 0.0);

    void tick() override;

    void send(Packet &packet, const std::function<void()> &callback = nullptr) const;

    void disconnect(const std::string &reason) const;

    ServerWorld &getServerWorld() const { return dynamic_cast<ServerWorld &>(getWorld()); }

    void shoot() const;
};

#endif //XPILOT_SERVER_SERVER_PLAYER_HPP
