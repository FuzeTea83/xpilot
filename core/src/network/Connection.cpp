#include "Connection.hpp"

#include <iostream>

#include "protocol/PacketRegistry.h"

ByteBuffer *Connection::encode(Packet &packet)
{
    const ByteBuffer *packetBuffer = packet.write();
    ByteBuffer *encodedByteBuffer = ByteBuffer::allocate(sizeof(uint32_t) + sizeof(uint8_t) + packetBuffer->position());
    encodedByteBuffer->putRelative<uint32_t>(packetBuffer->position() + sizeof(uint8_t));
    encodedByteBuffer->putRelative<uint8_t>(packet.getPacketId());
    encodedByteBuffer->putRelative<uint8_t>(packetBuffer->getAbsolute<uint8_t>(0, packetBuffer->position()),
                                            packetBuffer->position());
    return encodedByteBuffer;
}

Packet *Connection::decode(ByteBuffer *buffer)
{
    if (buffer->limit() < sizeof(uint32_t) + sizeof(uint8_t)) { return nullptr; }

    const uint32_t packetSize = *buffer->getRelative<uint32_t>();
    if (packetSize != buffer->remaining()) { return nullptr; }

    const uint8_t packetId = *buffer->getRelative<uint8_t>();
    return PacketRegistry::createPacket(packetId, ByteBuffer(*buffer, buffer->remaining(), buffer->position()));
}

Connection::Connection(Socket &socket, PacketListener &listener, const PacketFlow flow, ByteBuffer *buffer)
    : _socket(socket),
      _listener(listener),
      _flow(flow),
      _buffer(buffer) {}

Connection::Connection(Connection &&other) noexcept
    : _socket(other._socket),
      _listener(other._listener),
      _flow(other._flow),
      _buffer(other._buffer) { other._buffer = nullptr; }

Connection &Connection::operator=(Connection &&other) noexcept
{
    if (this != &other)
    {
        _socket = std::move(other._socket);
        _listener = other._listener;
        _flow = std::move(other._flow);
        delete _buffer;
        _buffer = other._buffer;
        other._buffer = nullptr;
    }
    return *this;
}

void Connection::send(Packet &packet) const
{
    ByteBuffer *buffer = encode(packet);
    buffer->flip();
    _socket.send(buffer);
}

void Connection::receive() const
{
    _buffer->compact();
    const ssize_t result = _socket.receive(_buffer);
    if (result == 0) { return; }
    if (result == -1) { std::cout << "Connection::receive(): failed to receive packet" << std::endl; }
    _buffer->flip();
    Packet *packet = decode(_buffer);
    if (packet != nullptr) { packet->handle(_listener); }
}
