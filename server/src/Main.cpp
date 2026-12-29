#include "XPilotServer.hpp"

int main(const int argc, char **argv)
{
    Socket::initialize();

    XPilotServer server;

    server.runServer();
    Socket::cleanup();

    return 0;
}
