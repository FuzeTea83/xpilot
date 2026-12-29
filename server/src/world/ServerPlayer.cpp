#include "ServerPlayer.hpp"

#include "network/ServerPacketListenerImpl.hpp"
#include "network/protocol/Packet.hpp"

ServerPlayer::ServerPlayer(const EntityId id, ServerWorld &world, const glm::dvec2 position, const double rotation)
    : Player(id, world, position, rotation) {}

void ServerPlayer::tick() { Player::tick(); }

void ServerPlayer::send(Packet &packet, const std::function<void()> &callback) const
{
    if (connection != nullptr) { connection->send(packet, callback); }
}

void ServerPlayer::disconnect(const std::string &reason) const
{
    if (connection != nullptr) { connection->disconnect(reason); }
}

void ServerPlayer::shoot() const
{
    ServerWorld &world = getServerWorld();
    const auto bullet = new Bullet(world.getNextEntityId(), world, getId(), position, rotation);
    world.addEntity(bullet);
}
