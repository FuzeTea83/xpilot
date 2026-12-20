#ifndef XPILOT_CORE_PACKET_REGISTRY_H
#define XPILOT_CORE_PACKET_REGISTRY_H

#include <functional>
#include <map>
#include <type_traits>
#include <utility>

#include "Packet.hpp"
#include "network/ByteBuffer.hpp"

class PacketRegistry
{
    using PacketFactory = std::function<Packet*(ByteBuffer)>;

    static std::map<PacketId, PacketFactory>& packetFactories()
    {
        static std::map<PacketId, PacketFactory> factories;
        return factories;
    }

    static PacketId nextId()
    {
        static PacketId next;
        return next++;
    }

public:
    template <typename T>
    static PacketId registerPacket()
    {
        static_assert(std::is_base_of_v<Packet, T>, "T must derive from Packet");
        PacketId id = nextId();
        auto& factories = packetFactories();
        factories.emplace(id, [](ByteBuffer b) { return new T(b); });
        return id;
    }

    static Packet* createPacket(const PacketId id, ByteBuffer buffer)
    {
        const auto it = packetFactories().find(id);
        if (it == packetFactories().end())
        {
            return nullptr;
        }
        return it->second(std::move(buffer));
    }
};


#endif //XPILOT_CORE_PACKET_REGISTRY_H
