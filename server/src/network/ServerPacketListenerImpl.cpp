#include "ServerPacketListenerImpl.hpp"

#include <cmath>
#include <iostream>

#include "network/protocol/clientbound/ClientBoundDisconnectPacket.hpp"

ServerPacketListenerImpl::ServerPacketListenerImpl(XPilotServer &server, Connection &connection, ServerPlayer &player)
    : _server(server), _connection(connection), _player(player) {}

ServerPacketListenerImpl::~ServerPacketListenerImpl() {}

void ServerPacketListenerImpl::tick() const { _connection.tick(); }

void ServerPacketListenerImpl::handleClientTickEndPacket(const ServerBoundClientTickEndPacket &packet)
{
    _receivedMovePacket = false;
}

void ServerPacketListenerImpl::handlePlayerMovePacket(const ServerBoundPlayerMovePacket &packet)
{
    if (_receivedMovePacket)
    {
        std::cerr << "Invalid PlayerMovePacket" << std::endl;
        _connection.disconnect(TODO);
        return;
    }
    if (!std::isfinite(packet.x) || !std::isfinite(packet.y) || !std::isfinite(packet.rotation))
    {
        std::cerr << "Invalid PlayerMovePacket" << std::endl;
        _connection.disconnect(TODO);
        return;
    }
    _receivedMovePacket = true;
    _player.position = glm::dvec2(packet.x, packet.y);
    _player.rotation = packet.rotation;
}

void ServerPacketListenerImpl::handlePlayerShootPacket(const ServerBoundPlayerShootPacket &packet)
{
    _player.tryShoot();
}

void ServerPacketListenerImpl::handlePongPacket(const ServerBoundPongPacket &packet) {}

void ServerPacketListenerImpl::send(Packet &packet, const bool flush) const { _connection.send(packet, flush); }

void ServerPacketListenerImpl::send(Packet &packet, const std::function<void()> &callback) const
{
    _connection.send(packet, callback);
}

void ServerPacketListenerImpl::disconnect(const std::string &reason) const
{
    ClientBoundDisconnectPacket p(reason.c_str());
    _connection.send(p, [&] { _connection.disconnect(TODO); });
}

void ServerPacketListenerImpl::onDisconnect(const std::string &reason)
{
    _player.markConnectionClosed();
}
