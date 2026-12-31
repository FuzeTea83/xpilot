#ifndef XPILOT_SERVER_PLAYER_LIST_HPP
#define XPILOT_SERVER_PLAYER_LIST_HPP

#include <vector>

#include "network/Connection.hpp"
#include "world/entity/Entity.hpp"

class XPilotServer;
class ServerPlayer;

class PlayerList
{
    XPilotServer &_server;
    std::vector<ServerPlayer *> _players;

public:
    explicit PlayerList(XPilotServer &server);

    void addPlayer(Connection &connection);

    void removePlayer(ServerPlayer *player);

    const std::vector<ServerPlayer *> &getPlayers() const;

    size_t getPlayerCount() const;

    ServerPlayer *getPlayerById(EntityId id) const;

    void broadcastOtherThan(const ServerPlayer *excludedPlayer, Packet &packet) const;

    void broadcastAll(Packet &packet) const;
};


#endif //XPILOT_SERVER_PLAYER_LIST_HPP
