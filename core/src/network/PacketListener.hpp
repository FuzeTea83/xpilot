#ifndef XPILOT_CORE_PACKET_LISTENER_HPP
#define XPILOT_CORE_PACKET_LISTENER_HPP

#include <string>

struct PacketListener
{
    virtual ~PacketListener() = default;

    virtual void onDisconnect(const std::string &reason) = 0;
};

#endif //XPILOT_CORE_PACKET_LISTENER_HPP
