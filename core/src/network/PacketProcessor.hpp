#ifndef XPILOT_CORE_PACKET_PROCESSOR_HPP
#define XPILOT_CORE_PACKET_PROCESSOR_HPP

#include <atomic>
#include <condition_variable>
#include <mutex>
#include <queue>

#include "protocol/Packet.hpp"

class PacketProcessor
{
    std::atomic<bool> _closed;
    std::mutex _mutex;
    std::condition_variable _cv;
    std::queue<std::pair<PacketListener &, Packet *>> _packetQueue;

public:
    explicit PacketProcessor();

    ~PacketProcessor();

    PacketProcessor(const PacketProcessor &) = delete;

    PacketProcessor &operator=(const PacketProcessor &) = delete;

    PacketProcessor &operator=(PacketProcessor &&other) noexcept;

    PacketProcessor(PacketProcessor &&other) noexcept;

    void close();

    void scheduleIfPossible(PacketListener &listener, Packet *packet);

    void processQueuedPackets();
};


#endif //XPILOT_CORE_PACKET_PROCESSOR_HPP
