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
        const auto &[listener, packet] = _packetQueue.front();
        _packetQueue.pop();
        delete packet;
    }
}

PacketProcessor &PacketProcessor::operator=(PacketProcessor &&other) noexcept
{
    if (this != &other)
    {
        _closed = other._closed;
        _packetQueue = std::move(other._packetQueue);
    }
    return *this;
}

PacketProcessor::PacketProcessor(PacketProcessor &&other) noexcept
    : _closed(other._closed), _packetQueue(std::move(other._packetQueue)) {}

void PacketProcessor::close()
{
    _closed = true;
    _cv.notify_all();
}

void PacketProcessor::scheduleIfPossible(PacketListener &listener, Packet *packet)
{
    if (_closed) { throw std::runtime_error("Server already shutting down"); }
    std::lock_guard lock(_mutex);
    _packetQueue.push(std::make_pair(std::ref(listener), packet));
    _cv.notify_one();
}

void PacketProcessor::processQueuedPackets()
{
    if (_closed) { return; }

    std::unique_lock lock(_mutex);
    _cv.wait(lock, [this] { return !_packetQueue.empty(); });

    while (!_packetQueue.empty())
    {
        const auto &[listener, packet] = _packetQueue.front();
        _packetQueue.pop();

        lock.unlock();
        try { packet->handle(listener); }
        catch (const std::exception &e) { std::cerr << "Error handling packet: " << e.what() << std::endl; }
        delete packet;
    }
}
