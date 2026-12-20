#ifndef XPILOT_CORE_SOCKET_HPP
#define XPILOT_CORE_SOCKET_HPP

#include "ByteBuffer.hpp"

#ifdef _WIN32
#include <winsock2.h>
#include <ws2tcpip.h>
#pragma comment(lib, "ws2_32.lib")
#else
#include <netinet/in.h>
#include <sys/socket.h>
#endif

class Socket
{
#ifdef _WIN32
    SOCKET _s;
    Socket(SOCKET s) : _s(s) {}
#else
    int _s;
    explicit Socket(const int s) : _s(s) {}
#endif
    bool closed = false;

public:
    Socket();

    ~Socket();

    Socket(Socket &other) = delete;

    Socket operator=(Socket &other) = delete;

    Socket(Socket &&other) noexcept;

    Socket &operator=(Socket &&other) noexcept;

    int bind(sockaddr_in *addr) const;

    int listen() const;

    Socket accept() const;

    int connect(sockaddr_in *addr) const;

    void send(ByteBuffer *buffer) const;

    ssize_t receive(ByteBuffer *buffer) const;

    void close();
};


#endif //XPILOT_CORE_SOCKET_HPP
