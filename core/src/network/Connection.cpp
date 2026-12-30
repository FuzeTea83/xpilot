#include "Connection.hpp"

#include <iostream>

#include "protocol/PacketRegistry.h"

Connection::Connection(Socket &socket, PacketProcessor &packetProcessor, ByteBuffer *inBuffer,
                       ByteBuffer *outBuffer)
    : _socket(socket),
      _packetProcessor(packetProcessor),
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
    if (_connectionThread.joinable()) { _connectionThread.join(); }
}

Connection::Connection(Connection &&other) noexcept
    : _socket(other._socket),
      _packetProcessor(other._packetProcessor), _listener(other._listener),
      _inBuffer(other._inBuffer),
      _outBuffer(other._outBuffer)
{
    _running.store(other._running.load());
    _connectionThread = std::move(other._connectionThread);

    other._listener = nullptr;
    other._inBuffer = nullptr;
    other._outBuffer = nullptr;
}

Connection &Connection::operator=(Connection &&other) noexcept
{
    if (this != &other)
    {
        _socket = std::move(other._socket);
        _packetProcessor = std::move(other._packetProcessor);
        _listener = std::move(other._listener);
        _inBuffer = std::move(other._inBuffer);
        _outBuffer = std::move(other._outBuffer);
        _running.store(other._running.load());
        _connectionThread = std::move(other._connectionThread);

        other._listener = nullptr;
        other._inBuffer = nullptr;
        other._outBuffer = nullptr;
    }
    return *this;
}

Connection Connection::connectToServer(const std::string &host, const uint16_t port, PacketProcessor &packetProcessor)
{
    Socket socket;
    Connection connection(socket, packetProcessor);
    if (!socket.connect(host.c_str(), port))
    {
        std::cerr << "Connection::connectToServer(): failed to connect to server" << std::endl;
        const int error = socket.lastError();
        std::cerr << "Error: " << strerror(error) << std::endl;
        throw std::runtime_error("Failed to connect to server");
    }
    return Connection(socket, packetProcessor);
}

void Connection::setPacketListener(PacketListener *listener) { _listener = listener; }

void Connection::send(Packet &packet, const bool flush) const
{
    if (isDisconnected())
    {
        std::cerr << "Connection::send(): connection is closed" << std::endl;
        return;
    }

    encodePacket(packet);
    if (flush) { this->flush(); }
}

void Connection::send(Packet &packet, const std::function<void()> &callback) const
{
    if (isDisconnected())
    {
        std::cerr << "Connection::send(): connection is closed" << std::endl;
        return;
    }

    encodePacket(packet);
    flush();
    if (callback != nullptr) { callback(); }
}

void Connection::flush() const
{
    if (isDisconnected())
    {
        std::cerr << "Connection::flush(): connection is closed" << std::endl;
        return;
    }

    _outBuffer->flip();
    const int result = _socket.send(_outBuffer);

    if (result == -1)
    {
        std::cerr << "Connection::flush(): failed to flush buffer" << std::endl;
        const int error = _socket.lastError();
        std::cerr << "Error: " << strerror(error) << std::endl;
    }

    _outBuffer->clear();
}

void Connection::disconnect()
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

    _listener->onDisconnect("Connection closed");

    if (_connectionThread.joinable()) { _connectionThread.join(); }
}

bool Connection::isDisconnected() const { return !_running.load(); }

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
        disconnect();
        return nullptr;
    }

    if (result == 0)
    {
        std::cout << "Connection::receive(): connection closed by peer" << std::endl;
        disconnect();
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
        _packetProcessor.scheduleIfPossible(*_listener, packet);
    }
}
