#include "Connection.hpp"

#include <iostream>
#include <stdexcept>
#include <utility>

#include "protocol/PacketRegistry.h"

Connection::Connection(Socket &&socket, PacketProcessor &packetProcessor, ByteBuffer *inBuffer, ByteBuffer *outBuffer)
    : _socket(std::move(socket)),
      _packetProcessor(packetProcessor),
      _listener(nullptr),
      _inBuffer(inBuffer),
      _outBuffer(outBuffer),
      _running(false) { if (_inBuffer == nullptr || _outBuffer == nullptr) { throw std::invalid_argument("Buffers cannot be null"); } }

Connection::~Connection()
{
    disconnect();
    if (_connectionThread.joinable() && _connectionThread.get_id() != std::this_thread::get_id()) { _connectionThread.join(); }
    delete _inBuffer;
    delete _outBuffer;
}

std::unique_ptr<Connection> Connection::connectToServer(const std::string &host, const uint16_t port, PacketProcessor &packetProcessor)
{
    Socket socket;
    if (socket.connect(host.c_str(), port) == -1)
    {
        std::cerr << "Connection::connectToServer(): failed to connect to server" << std::endl;
        const int error = socket.lastError();
        std::cerr << "Error: " << strerror(error) << std::endl;
        throw std::runtime_error("Failed to connect to server");
    }
    return std::make_unique<Connection>(std::move(socket), packetProcessor);
}

void Connection::setPacketListener(PacketListener *listener)
{
    if (listener == nullptr) { throw std::invalid_argument("Packet listener cannot be null"); }
    if (_listener != nullptr) { throw std::logic_error("Packet listener is already set"); }
    _listener = listener;
    _inBuffer->flip();
    _running.store(true);
    _connectionThread = std::thread([this] { receiveLoop(); });
}

void Connection::send(Packet &packet, const bool flush) const
{
    if (isDisconnected())
    {
        std::cerr << "Connection::send(): connection is closed" << std::endl;
        return;
    }

    encodePacket(packet);
    if (flush) { flushUnsafe(); }
}

void Connection::send(Packet &packet, const std::function<void()> &callback) const
{
    if (isDisconnected())
    {
        std::cerr << "Connection::send(): connection is closed" << std::endl;
        return;
    }

    encodePacket(packet);
    flushUnsafe();
    if (callback != nullptr) { callback(); }
}

void Connection::flush() const
{
    if (isDisconnected())
    {
        std::cerr << "Connection::flush(): connection is closed" << std::endl;
        return;
    }
    flushUnsafe();
}

void Connection::tick() const { flush(); }

void Connection::disconnect(const char *reason)
{
    if (isDisconnected()) { return; }
    _running.store(false);
    if (_socket.shutdownAndClose() == -1)
    {
        std::cerr << "Connection::disconnect(): failed to shutdown and close socket" << std::endl;
        const int error = _socket.lastError();
        std::cerr << "Error: " << strerror(error) << std::endl;
        _socket.close();
    }

    if (_listener != nullptr) { _listener->onDisconnect(reason == nullptr ? "Connection closed" : reason); }

    if (_connectionThread.joinable() && _connectionThread.get_id() != std::this_thread::get_id()) { _connectionThread.join(); }
}

bool Connection::isDisconnected() const { return !_running.load(); }

void Connection::encodePacket(Packet &packet) const
{
    ByteBuffer *packetBuffer = ByteBuffer::wrap(_outBuffer->buffer(), _outBuffer->capacity(),
                                                sizeof(uint32_t) + sizeof(PacketId) + _outBuffer->position());
    packet.write(*packetBuffer);
    _outBuffer->putRelative<uint32_t>(packetBuffer->position() + sizeof(PacketId));
    _outBuffer->putRelative<PacketId>(packet.getPacketId());
    _outBuffer->position(_outBuffer->position() + packetBuffer->position());
    delete packetBuffer;
}

Packet *Connection::decodePacket()
{
    if (_inBuffer->limit() < sizeof(uint32_t) + sizeof(PacketId)) { return nullptr; }

    const uint32_t packetSize = *_inBuffer->getRelative<uint32_t>();
    if (packetSize < sizeof(PacketId) || packetSize > _inBuffer->capacity() - sizeof(uint32_t))
    {
        std::cerr << "Connection::decodePacket(): invalid packet size" << std::endl;
        disconnect("Invalid packet size");
        return nullptr;
    }
    if (packetSize > _inBuffer->remaining())
    {
        _inBuffer->position(_inBuffer->position() - sizeof(uint32_t));
        return nullptr;
    }

    const PacketId packetId = *_inBuffer->getRelative<PacketId>();
    Packet *packet;
    try
    {
        ByteBuffer *packetBuffer = ByteBuffer::wrap(_inBuffer->buffer(), _inBuffer->capacity(), _inBuffer->position());
        packet = PacketRegistry::createPacket(packetId, *packetBuffer);
    }
    catch (const std::exception &e)
    {
        std::cerr << "Connection::decodePacket(): malformed packet: " << e.what() << std::endl;
        disconnect("Malformed packet");
        return nullptr;
    }
    _inBuffer->position(_inBuffer->position() + packetSize - sizeof(PacketId));
    return packet;
}

void Connection::receive(std::queue<Packet *> &packets)
{
    _inBuffer->compact();
    const ssize_t result = _socket.receive(_inBuffer);

    if (result == -1)
    {
        std::cerr << "Connection::receive(): failed to receive packet" << std::endl;
        const int error = _socket.lastError();
        std::cerr << "Error: " << strerror(error) << std::endl;
        disconnect("Failed to receive packet");
        return;
    }

    if (result == 0)
    {
        disconnect("Connection closed by peer");
        return;
    }

    _inBuffer->flip();
    Packet *packet;
    do
    {
        packet = decodePacket();
        if (packet != nullptr) { packets.emplace(packet); }
    }
    while (_inBuffer->remaining() && packet != nullptr);
}

void Connection::receiveLoop() noexcept
{
    std::queue<Packet *> packets;
    while (_running.load())
    {
        receive(packets);
        while (!packets.empty())
        {
            Packet *packet = packets.front();
            packets.pop();
            try { _packetProcessor.scheduleIfPossible(*_listener, packet); }
            catch (const std::runtime_error &)
            {
                disconnect("Failed to process packet");
                break;
            }
        }
    }
}

void Connection::flushUnsafe() const
{
    _outBuffer->flip();
    const ssize_t result = _socket.send(_outBuffer);

    if (result == -1)
    {
        std::cerr << "Connection::flush(): failed to flush buffer" << std::endl;
        const int error = _socket.lastError();
        std::cerr << "Error: " << strerror(error) << std::endl;
    }

    _outBuffer->clear();
}
