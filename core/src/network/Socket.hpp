#ifndef XPILOT_CORE_SOCKET_HPP
#define XPILOT_CORE_SOCKET_HPP

#include <csignal>

#include "ByteBuffer.hpp"

#ifdef _WIN32
#include <winsock2.h>
#include <ws2tcpip.h>
#pragma comment(lib, "ws2_32.lib")
using sock_t = SOCKET;
#define invalidSocket INVALID_SOCKET
#define closeSocket closesocket
#else
#include <netinet/in.h>
#include <netinet/tcp.h>
using sock_t = int;
#define invalidSocket -1
#define closeSocket close
#endif

class Socket
{
    sock_t _s;

    explicit Socket(sock_t s);

    int createSocket();

    bool checkValidAndCreate();

public:
    static void initialize();

    static void cleanup();

    Socket();

    ~Socket();

    Socket(Socket &other) = delete;

    Socket operator=(Socket &other) = delete;

    Socket(Socket &&other) noexcept;

    Socket &operator=(Socket &&other) noexcept;

    int bind(uint16_t port);

    int listen() const;

    Socket *accept(sockaddr_in *peerAddr = nullptr) const;

    int connect(const char *ip, uint16_t port);

    ssize_t send(const ByteBuffer *buffer) const;

    ssize_t receive(ByteBuffer *buffer) const;

    int shutdown(int how = SHUT_RDWR) const;

    int close();

    int shutdownAndClose(int how = SHUT_RDWR);

    int setNonBlocking(bool enabled);

    int setNoDelay(bool enabled);

    int setKeepAlive(bool enabled);

    int setReceiveTimeout(int ms);

    int setSendTimeout(int ms);

    bool isValid() const;

    int lastError() const;
};


#endif //XPILOT_CORE_SOCKET_HPP
