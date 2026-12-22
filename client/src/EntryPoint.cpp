#include "XPilotClient.h"

int main(int argc, char **argv)
{
    std::vector<std::string> args = {argv, argv + argc};
    auto* client = new XPilotClient(args);

    client->Run();

    delete client;

    return 0;
}
