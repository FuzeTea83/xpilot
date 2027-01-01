#include "ClientWorld.hpp"

ClientWorld::ClientWorld(XPilotClient &_client, const long seed) : World(seed), _client(_client) {}

XPilotClient &ClientWorld::getClient() const { return _client; }
