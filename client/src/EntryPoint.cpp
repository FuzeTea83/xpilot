#include "XPilotClient.h"

int main(int argc, char **argv)
{
    std::vector<std::string> args = {argv, argv + argc};
    XPilotClient client(args);
    client.Run();
    return 0;
}
