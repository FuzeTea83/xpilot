#include "ClientPlayer.hpp"

#include "network/ClientPacketListenerImpl.hpp"
#include "network/protocol/serverbound/ServerBoundClientTickEndPacket.hpp"
#include "network/protocol/serverbound/ServerBoundPlayerMovePacket.hpp"
#include "network/protocol/serverbound/ServerBoundPlayerShootPacket.hpp"

ClientPlayer::ClientPlayer(const ClientPacketListenerImpl &connection, const EntityId id, World &world, const glm::dvec2 &position,
                           const double rotation)
    : Player(id, world, position, rotation), connection(connection) {}

void ClientPlayer::tick()
{
    if (_connectionClosed.load()) { return; }
    Player::tick();
    if (position != oldPosition || oldRotation != rotation || tickCount % 20 == 0) { sendPosition(); }
    sendClientTickEnd();
    connection.tick();
}

void ClientPlayer::shoot()
{
    if (_connectionClosed.load()) { return; }
    ServerBoundPlayerShootPacket packet;
    connection.send(packet);
}

void ClientPlayer::sendPosition() const
{
    if (_connectionClosed.load()) { return; }
    ServerBoundPlayerMovePacket packet(position.x, position.y, rotation);
    connection.send(packet);
}

void ClientPlayer::sendClientTickEnd() const
{
    if (_connectionClosed.load()) { return; }
    ServerBoundClientTickEndPacket packet;
    connection.send(packet);
}

void ClientPlayer::markConnectionClosed() { _connectionClosed.store(true); }
