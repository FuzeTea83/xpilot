#include "ServerPlayer.hpp"

#include "PlayerList.hpp"
#include "XPilotServer.hpp"
#include "network/ServerPacketListenerImpl.hpp"
#include "network/protocol/Packet.hpp"

ServerPlayer::ServerPlayer(const EntityId id, ServerWorld &world, const glm::dvec2 position, const double rotation)
    : Player(id, world, position, rotation) {}

ServerPlayer::~ServerPlayer() { delete _connection; }

void ServerPlayer::tick()
{
    if (_connectionClosed.load())
    {
        getWorld().getServer().getPlayerList().removePlayer(this);
        return;
    }
    Player::tick();
    if (oldPosition != position || oldRotation != rotation) { sendMovement(); }
    if (_connection != nullptr) { _connection->tick(); }
}

void ServerPlayer::setConnection(ServerPacketListenerImpl *connection)
{
    if (connection == nullptr) { throw std::invalid_argument("ServerPlayer::setConnection(): connection cannot be null"); }
    if (_connection != nullptr) { throw std::logic_error("ServerPlayer::setConnection(): connection already set"); }
    if (_connectionClosed.load()) { throw std::logic_error("ServerPlayer::setConnection(): connection already closed"); }
    _connection = connection;
}

void ServerPlayer::markConnectionClosed() { _connectionClosed.store(true); }

void ServerPlayer::sendMovement() const
{
    ServerBoundPlayerMovePacket packet(position.x, position.y, rotation);
    getWorld().getServer().getPlayerList().broadcastOtherThan(this, packet);
}

void ServerPlayer::send(Packet &packet, const bool flush) const
{
    if (_connectionClosed.load()) { return; }
    if (_connection != nullptr) { _connection->send(packet, flush); }
}

void ServerPlayer::send(Packet &packet, const std::function<void()> &callback) const
{
    if (_connectionClosed.load()) { return; }
    if (_connection != nullptr) { _connection->send(packet, callback); }
}

void ServerPlayer::disconnect(const std::string &reason) const { if (_connection != nullptr) { _connection->disconnect(reason); } }

ServerWorld &ServerPlayer::getWorld() const { return dynamic_cast<ServerWorld &>(Player::getWorld()); }

void ServerPlayer::shoot()
{
    ServerWorld &world = getWorld();
    const auto bullet = new Bullet(world.getNextEntityId(), world, getId(), position, rotation);
    world.addEntity(bullet);
    resetShootCooldown();
}
