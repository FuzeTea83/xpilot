#ifndef XPILOT_CLIENT_CLIENT_WORLD_HPP
#define XPILOT_CLIENT_CLIENT_WORLD_HPP

#include "world/World.hpp"

class XPilotClient;

class ClientWorld : public World
{
    XPilotClient &_client;

public:
    ClientWorld(XPilotClient &_client, long seed);

    XPilotClient &getClient() const;
};

#endif //XPILOT_CLIENT_CLIENT_WORLD_HPP
