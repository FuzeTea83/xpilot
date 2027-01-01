#include "ClientPacketListenerImpl.hpp"

#include <iostream>

#include "XPilotClient.h"
#include "network/protocol/serverbound/ServerBoundPongPacket.hpp"
#include "world/ClientPlayer.hpp"
#include "world/ClientWorld.hpp"
#include "world/World.hpp"
#include "world/entity/Bullet.hpp"

ClientPacketListenerImpl::ClientPacketListenerImpl(XPilotClient &client, Connection &connection)
    : _client(client), _connection(connection) {}

void ClientPacketListenerImpl::tick() const { _connection.tick(); }

void ClientPacketListenerImpl::onDisconnect(const std::string &reason)
{
    std::cerr << "Disconnected from server: " << reason << std::endl;
    if (_player != nullptr) { _player->markConnectionClosed(); }
}

void ClientPacketListenerImpl::handleAddEntityPacket(const ClientBoundAddEntityPacket &packet)
{
    if (!_playerId.has_value())
    {
        std::cerr << "ClientPacketListenerImpl::handleAddEntityPacket(): player ID not set, ignoring packet" << std::endl;
        return;
    }

    Entity *entity = nullptr;
    ClientWorld &world = _client.getWorld();
    const glm::dvec2 position(packet.x, packet.y);

    switch (packet.type)
    {
        case EntityType::Bullet:
        {
            if (!packet.ownerId.has_value())
            {
                std::cerr << "ClientPacketListenerImpl::handleAddEntityPacket(): Bullet packet missing owner ID, ignoring packet" << std::endl;
                return;
            }

            entity = new Bullet(packet.id, world, packet.ownerId.value(), position, packet.rotation);
            break;
        }
        case EntityType::Player:
        {
            if (packet.id == _playerId.value())
            {
                entity = _player = new ClientPlayer(*this, packet.id, world, position, packet.rotation);
            }
            else { entity = new Player(packet.id, world, position, packet.rotation); }
            break;
        }
    }
    world.addEntity(entity);
}

void ClientPacketListenerImpl::handleDisconnectPacket(const ClientBoundDisconnectPacket &packet)
{
    _connection.disconnect(packet.disconnectReason);
}

void ClientPacketListenerImpl::handleLoginPacket(const ClientBoundLoginPacket &packet)
{
    _playerId.emplace(packet.id);
}

void ClientPacketListenerImpl::handlePingPacket(const ClientBoundPingPacket &packet)
{
    ServerBoundPongPacket pongPacket(packet.id);
    _connection.send(pongPacket);
}

void ClientPacketListenerImpl::handlePlayerMovePacket(const ClientBoundPlayerMovePacket &packet)
{
    Entity *entity = _client.getWorld().getEntity(packet.id);
    if (entity != nullptr)
    {
        entity->position = glm::dvec2(packet.x, packet.y);
        entity->rotation = packet.rotation;
    }
}

void ClientPacketListenerImpl::handlePlayerPositionSyncPacket(const ClientBoundPlayerPositionSyncPacket &packet)
{
    if (_player == nullptr)
    {
        std::cerr << "ClientPacketListenerImpl::handlePlayerPositionSyncPacket(): player not set, ignoring packet" << std::endl;
        return;
    }

    _player->position = glm::dvec2(packet.x, packet.y);
    _player->rotation = packet.rotation;
}

void ClientPacketListenerImpl::handleRemoveEntityPacket(const ClientBoundRemoveEntityPacket &packet)
{
    Entity *entity = _client.getWorld().getEntity(packet.id);
    if (entity != nullptr) { entity->remove(); }
    if (packet.id == _playerId.value()) { _player = nullptr; }
}

void ClientPacketListenerImpl::handleWorldSeedPacket(const ClientBoundWorldSeedPacket &packet)
{
    _client.getWorld().generate(packet.seed);
}

void ClientPacketListenerImpl::send(Packet &packet, const bool flush) const { _connection.send(packet, flush); }

void ClientPacketListenerImpl::send(Packet &packet, const std::function<void()> &callback) const { _connection.send(packet, callback); }
