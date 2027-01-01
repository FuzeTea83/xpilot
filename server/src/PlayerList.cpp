#include "PlayerList.hpp"

#include <algorithm>
#include <iostream>

#include "network/ServerPacketListenerImpl.hpp"
#include "network/protocol/clientbound/ClientBoundLoginPacket.hpp"
#include "network/protocol/clientbound/ClientBoundWorldSeedPacket.hpp"
#include "world/ServerWorld.hpp"

PlayerList::PlayerList(XPilotServer &server) : _server(server) {}

void PlayerList::addPlayer(Connection &connection)
{
    ServerWorld &world = _server.getWorld();
    const EntityId newPlayerId = world.getNextEntityId();
    const glm::dvec2 spawnPosition = world.getSpawnPosition();
    const auto player = new ServerPlayer(newPlayerId, world, spawnPosition);
    const auto playerConnection = new ServerPacketListenerImpl(_server, connection, *player);
    player->setConnection(playerConnection);
    connection.setPacketListener(playerConnection);
    _players.push_back(player);

    ClientBoundLoginPacket loginPacket(player->getId());
    playerConnection->send(loginPacket, false);
    ClientBoundWorldSeedPacket worldSeedPacket(world.getSeed());
    playerConnection->send(worldSeedPacket, false);

    world.addEntity(player);
    std::cout << "Player connected with ID: " << player->getId() << std::endl;
}

void PlayerList::removePlayer(ServerPlayer *player)
{
    const auto it = std::find(_players.begin(), _players.end(), player);
    if (it != _players.end()) { _players.erase(it); }
    _server.getWorld().removeEntity(player);
}

const std::vector<ServerPlayer *> &PlayerList::getPlayers() const { return _players; }

size_t PlayerList::getPlayerCount() const { return _players.size(); }

ServerPlayer *PlayerList::getPlayerById(const EntityId id) const
{
    for (const auto player: _players) { if (player->getId() == id) { return player; } }
    return nullptr;
}

void PlayerList::broadcastOtherThan(const ServerPlayer *excludedPlayer, Packet &packet) const
{
    for (const auto player: _players) { if (player != excludedPlayer) { player->send(packet); } }
}


void PlayerList::broadcastAll(Packet &packet) const
{
    for (const auto player: _players) { player->send(packet); }
}
