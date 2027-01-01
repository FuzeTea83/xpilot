#ifndef XPILOT_CORE_CONNECTION_HPP
#define XPILOT_CORE_CONNECTION_HPP

#include <atomic>
#include <functional>
#include <thread>

#include "ByteBuffer.hpp"
#include "PacketProcessor.hpp"
#include "Socket.hpp"
#include "protocol/Packet.hpp"

class Connection
{
    Socket _socket;
    PacketProcessor &_packetProcessor;
    PacketListener *_listener;
    ByteBuffer *_inBuffer;
    ByteBuffer *_outBuffer;
    std::thread _connectionThread;
    std::atomic<bool> _running;

public:
    explicit Connection(Socket &&socket, PacketProcessor &packetProcessor,
                        ByteBuffer *inBuffer = ByteBuffer::allocate(4096),
                        ByteBuffer *outBuffer = ByteBuffer::allocate(4096));

    ~Connection();

    Connection(Connection &) = delete;

    Connection &operator=(Connection &) = delete;

    Connection(Connection &&) = delete;

    Connection &operator=(Connection &&) = delete;

    static std::unique_ptr<Connection> connectToServer(const std::string &host, uint16_t port, PacketProcessor &packetProcessor);

    void setPacketListener(PacketListener *listener);

    void send(Packet &packet, bool flush = true) const;

    void send(Packet &packet, const std::function<void()> &callback) const;

    void flush() const;

    void tick() const;

    void disconnect(const char *reason = nullptr);

    bool isDisconnected() const;

private:
    void encodePacket(Packet &packet) const;

    Packet *decodePacket();

    void receive(std::queue<Packet *> &packets);

    void receiveLoop() noexcept;

    void flushUnsafe() const;
};

#endif //XPILOT_CORE_CONNECTION_HPP
