#include "Connection.hpp"

#include <iostream>

#include "protocol/PacketRegistry.h"

void Connection::encodePacket(Packet &packet) const
{
    ByteBuffer packetBuffer(*_outBuffer, _outBuffer->capacity(),
                            sizeof(uint32_t) + sizeof(uint8_t) + _outBuffer->position());
    packet.write(packetBuffer);
    _outBuffer->putRelative<uint32_t>(packetBuffer.position() + sizeof(uint8_t));
    _outBuffer->putRelative<uint8_t>(packet.getPacketId());
    _outBuffer->position(_outBuffer->position() + packetBuffer.position());
}

Packet *Connection::decodePacket() const
{
    if (_inBuffer->limit() < sizeof(uint32_t) + sizeof(uint8_t)) { return nullptr; }

    const uint32_t packetSize = *_inBuffer->getRelative<uint32_t>();
    if (packetSize > _inBuffer->remaining())
    {
        _inBuffer->position(_inBuffer->position() - sizeof(uint32_t));
        return nullptr;
    }

    const uint8_t packetId = *_inBuffer->getRelative<uint8_t>();
    Packet *packet = PacketRegistry::createPacket(
        packetId, ByteBuffer(*_inBuffer, _inBuffer->remaining(), _inBuffer->position()));

    _inBuffer->position(_inBuffer->position() + packetSize - sizeof(uint8_t));
    return packet;
}

Packet *Connection::receive()
{
    _inBuffer->compact();
    const ssize_t result = _socket.receive(_inBuffer);

    if (result == -1)
    {
        std::cerr << "Connection::receive(): failed to receive packet" << std::endl;
        const int error = _socket.lastError();
        std::cerr << "Error: " << strerror(error) << std::endl;
        _running.store(false);
        return nullptr;
    }

    if (result == 0)
    {
        std::cout << "Connection::receive(): connection closed by peer" << std::endl;
        _running.store(false);
        return nullptr;
    }

    _inBuffer->flip();
    return decodePacket();
}

void Connection::receiveLoop()
{
    while (_running.load())
    {
        Packet *packet = receive();
        if (packet == nullptr) { continue; }
        {
            std::lock_guard lock(_mutex);
            _packetQueue.push(packet);
        }
        _cv.notify_one();
    }
}


Connection::Connection(Socket &socket, PacketListener &listener, const PacketFlow flow, ByteBuffer *inBuffer,
                       ByteBuffer *outBuffer)
    : _socket(socket),
      _listener(listener),
      _flow(flow),
      _inBuffer(inBuffer),
      _outBuffer(outBuffer)
{
    _inBuffer->flip();
    _running.store(true);
    _connectionThread = std::thread([this] { receiveLoop(); });
}

Connection::~Connection()
{
    delete _inBuffer;
    delete _outBuffer;
    _running.store(false);
    _cv.notify_all();
    if (_connectionThread.joinable())
    {
        _connectionThread.join();
    }
}

Connection::Connection(Connection &&other) noexcept
    : _socket(other._socket),
      _listener(other._listener),
      _flow(other._flow),
      _inBuffer(other._inBuffer),
      _outBuffer(other._outBuffer)
{
    _running.store(other._running.load());
    _connectionThread = std::move(other._connectionThread);

    other._inBuffer = nullptr;
    other._outBuffer = nullptr;
}

Connection &Connection::operator=(Connection &&other) noexcept
{
    if (this != &other)
    {
        _socket = std::move(other._socket);
        _listener = other._listener;
        _flow = std::move(other._flow);
        _inBuffer = std::move(other._inBuffer);
        _outBuffer = std::move(other._outBuffer);
        _running.store(other._running.load());
        _connectionThread = std::move(other._connectionThread);
        other._inBuffer = nullptr;
        other._outBuffer = nullptr;
    }
    return *this;
}

void Connection::send(Packet &packet) const
{
    if (isDisconnected())
    {
        std::cerr << "Connection::send(): connection is closed" << std::endl;
        return;
    }

    encodePacket(packet);
    _outBuffer->flip();

    const int result = _socket.send(_outBuffer);

    if (result == -1)
    {
        std::cerr << "Connection::send(): failed to send packet" << std::endl;
        const int error = _socket.lastError();
        std::cerr << "Error: " << strerror(error) << std::endl;
    }

    _outBuffer->clear();
}

bool Connection::hasPacket() const
{
    std::lock_guard lock(_mutex);
    return !_packetQueue.empty();
}

void Connection::handlePacket()
{
    std::unique_lock lock(_mutex);
    _cv.wait(lock, [this] { return !_packetQueue.empty(); });

    Packet *packet = _packetQueue.front();
    _packetQueue.pop();

    lock.unlock();

    packet->handle(_listener);
    delete packet;
}

bool Connection::isDisconnected() const { return !_running.load(); }
