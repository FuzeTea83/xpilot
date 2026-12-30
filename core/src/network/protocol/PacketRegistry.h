#ifndef XPILOT_CORE_PACKET_REGISTRY_H
#define XPILOT_CORE_PACKET_REGISTRY_H

#include <functional>
#include <map>
#include <type_traits>
#include <utility>

#include "Packet.hpp"
#include "clientbound/ClientBoundAddEntityPacket.hpp"
#include "clientbound/ClientBoundCorrectPlayerPositionPacket.hpp"
#include "clientbound/ClientBoundPingPacket.hpp"
#include "clientbound/ClientBoundPlayerMovePacket.hpp"
#include "clientbound/ClientBoundRemoveEntityPacket.hpp"
#include "clientbound/ClientBoundWorldSeedPacket.hpp"
#include "network/ByteBuffer.hpp"
#include "serverbound/ServerBoundClientTickEndPacket.hpp"
#include "clientbound/ClientBoundDisconnectPacket.hpp"
#include "clientbound/ClientBoundLoginPacket.hpp"
#include "serverbound/ServerBoundPlayerMovePacket.hpp"
#include "serverbound/ServerBoundPlayerShootPacket.hpp"
#include "serverbound/ServerBoundPongPacket.hpp"

class PacketRegistry
{
    using PacketFactory = std::function<Packet*(ByteBuffer)>;

    static std::map<PacketId, PacketFactory> &packetFactories()
    {
        static std::map<PacketId, PacketFactory> factories;
        return factories;
    }

    static PacketId nextId()
    {
        static PacketId next;
        return next++;
    }

    PacketRegistry() = default;

public:
    template<typename T>
    static PacketId registerPacket()
    {
        static_assert(std::is_base_of_v<Packet, T>, "T must derive from Packet");
        PacketId id = nextId();
        auto &factories = packetFactories();
        factories.emplace(id, [](ByteBuffer b) { return new T(b); });
        return id;
    }

    static Packet *createPacket(const PacketId id, ByteBuffer &buffer)
    {
        const auto it = packetFactories().find(id);
        if (it == packetFactories().end()) { return nullptr; }
        return it->second(std::move(buffer));
    }
};

inline const PacketId ClientBoundAddEntityPacketId = PacketRegistry::registerPacket<ClientBoundAddEntityPacket>();
inline const PacketId ClientBoundCorrectPlayerPositionPacketId = PacketRegistry::registerPacket<ClientBoundCorrectPlayerPositionPacket>();
inline const PacketId ClientBoundDisconnectPacketId = PacketRegistry::registerPacket<ClientBoundDisconnectPacket>();
inline const PacketId ClientBoundLoginPacketId = PacketRegistry::registerPacket<ClientBoundLoginPacket>();
inline const PacketId ClientBoundPingPacketId = PacketRegistry::registerPacket<ClientBoundPingPacket>();
inline const PacketId ClientBoundPlayerMovePacketId = PacketRegistry::registerPacket<ClientBoundPlayerMovePacket>();
inline const PacketId ClientBoundRemoveGameObjectPacketId = PacketRegistry::registerPacket<ClientBoundRemoveEntityPacket>();
inline const PacketId ClientBoundWorldSeedPacketId = PacketRegistry::registerPacket<ClientBoundWorldSeedPacket>();

inline const PacketId ServerBoundClientTickEndPacketId = PacketRegistry::registerPacket<ServerBoundClientTickEndPacket>();
inline const PacketId ServerBoundPlayerMovePacketId = PacketRegistry::registerPacket<ServerBoundPlayerMovePacket>();
inline const PacketId ServerBoundPlayerShootPacketId = PacketRegistry::registerPacket<ServerBoundPlayerShootPacket>();
inline const PacketId ServerBoundPongPacketId = PacketRegistry::registerPacket<ServerBoundPongPacket>();

#endif //XPILOT_CORE_PACKET_REGISTRY_H
