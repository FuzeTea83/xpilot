#include "ServerPacketListenerImpl.hpp"

#include <iostream>

ServerPacketListenerImpl::ServerPacketListenerImpl(XPilotServer &server, Connection &connection, ServerPlayer &player)
    : _server(server), _connection(connection), _player(player) {}

ServerPacketListenerImpl::~ServerPacketListenerImpl() {}

void ServerPacketListenerImpl::handlePlayerMovePacket(const ServerBoundPlayerMovePacket &packet)
{
    if (!_clientTickEnded)
    {
        std::cerr << "Received PlayerMovePacket before ClientTickEndPacket" << std::endl;
        _connection.disconnect();
        return;
    }
    _player.position = glm::dvec2(packet.x, packet.y);
    _player.rotation = packet.rotation;
}

void ServerPacketListenerImpl::handlePlayerShootPacket(const ServerBoundPlayerShootPacket &packet) {}

void ServerPacketListenerImpl::handlePongPacket(const ServerBoundPongPacket &packet) {}

void ServerPacketListenerImpl::send(Packet &packet, const std::function<void()> &callback) const
{
    _connection.send(packet, callback);
}

void ServerPacketListenerImpl::disconnect(const std::string &reason) const
{
    ClientBoundDisconnectPacket p(reason.c_str());
    _connection.send(p, [&] { _connection.disconnect(); });
}
