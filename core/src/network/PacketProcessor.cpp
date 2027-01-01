#include "PacketProcessor.hpp"

#include <iostream>
#include <mutex>
#include <stdexcept>

PacketProcessor::PacketProcessor() : _closed(false) {}

PacketProcessor::~PacketProcessor()
{
    close();
    while (!_packetQueue.empty())
    {
        const Packet *packet = _packetQueue.front().second;
        _packetQueue.pop();
        delete packet;
    }
}

PacketProcessor &PacketProcessor::operator=(PacketProcessor &&other) noexcept
{
    if (this != &other)
    {
        _closed.store(other._closed.load());
        _packetQueue = std::move(other._packetQueue);
    }
    return *this;
}

PacketProcessor::PacketProcessor(PacketProcessor &&other) noexcept
    : _closed(other._closed.load()), _packetQueue(std::move(other._packetQueue)) {}

void PacketProcessor::close()
{
    _closed = true;
    _cv.notify_all();
}

void PacketProcessor::scheduleIfPossible(PacketListener &listener, Packet *packet)
{
    std::lock_guard lock(_mutex);
    if (_closed.load())
    {
        delete packet;
        throw std::runtime_error("Server already shutting down");
    }
    _packetQueue.push(std::make_pair(std::ref(listener), packet));
    _cv.notify_one();
}

void PacketProcessor::processQueuedPackets()
{
    std::queue<std::pair<PacketListener &, Packet *> > packets;

    {
        std::unique_lock lock(_mutex);
        packets.swap(_packetQueue);
    }

    while (!packets.empty())
    {
        const auto [listener, packet] = packets.front();
        packets.pop();

        try { packet->handle(listener); }
        catch (const std::exception &e) { std::cerr << "Error handling packet: " << e.what() << std::endl; }
        delete packet;
    }
}
