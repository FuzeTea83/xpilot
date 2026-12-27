#include "Socket.hpp"

#include <fcntl.h>
#include <iostream>
#include <stdexcept>
#include <unistd.h>
#include <arpa/inet.h>

Socket::Socket(const sock_t s) : _s(s) {}

int Socket::createSocket()
{
    _s = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (_s == invalidSocket) { return -1; }
    constexpr int yes = 1;
    return ::setsockopt(_s, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof(yes));
}

bool Socket::checkValidAndCreate() { return isValid() || createSocket() == 0; }

void Socket::initialize()
{
#ifdef _WIN32
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);
#else
    signal(SIGPIPE, SIG_IGN);
#endif
}

void Socket::cleanup()
{
#ifdef _WIN32
    WSACleanup();
#endif
}

Socket::Socket() : _s(invalidSocket) {}

Socket::~Socket() { shutdownAndClose(); }

Socket::Socket(Socket &&other) noexcept : _s(other._s) { other._s = invalidSocket; }

Socket &Socket::operator=(Socket &&other) noexcept
{
    if (this != &other)
    {
        close();
        _s = other._s;
        other._s = invalidSocket;
    }
    return *this;
}

int Socket::bind(const uint16_t port)
{
    if (port == 0) { throw std::invalid_argument("Port cannot be 0"); }
    if (!checkValidAndCreate()) { return -1; }
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);
    addr.sin_addr.s_addr = INADDR_ANY;
    return ::bind(_s, reinterpret_cast<sockaddr *>(&addr), sizeof(addr));
}

int Socket::listen() const
{
    if (!isValid()) { return -1; }
    return ::listen(_s, SOMAXCONN);
}

Socket *Socket::accept(sockaddr_in *peerAddr) const
{
    if (!isValid()) { return nullptr; }

    socklen_t len = sizeof(peerAddr);
    const sock_t s = ::accept(_s, reinterpret_cast<sockaddr *>(peerAddr != nullptr ? peerAddr : nullptr),
                              peerAddr != nullptr ? &len : nullptr);
    if (s == invalidSocket) { return nullptr; }
    return new Socket(s);
}

int Socket::connect(const char *ip, const uint16_t port)
{
    if (ip == nullptr) { throw std::invalid_argument("IP address cannot be null"); }
    if (port == 0) { throw std::invalid_argument("Port cannot be 0"); }
    if (!checkValidAndCreate()) { return -1; }

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);
    addr.sin_addr.s_addr = inet_addr(ip);

    return ::connect(_s, reinterpret_cast<sockaddr *>(&addr), sizeof(addr));
}

ssize_t Socket::send(const ByteBuffer *buffer) const
{
    if (buffer == nullptr) { throw std::invalid_argument("Buffer cannot be null"); }
    if (!isValid()) { return -1; }

    const uint16_t position = buffer->position();
    const uint16_t remaining = buffer->remaining();

    if (remaining == 0) { return 0; }


    ssize_t sent = 0;
    while (sent < remaining)
    {
        std::cout << "Sending " << remaining << " bytes from position " << position << std::endl;
        const char *arr = buffer->getAbsolute<char>(position + sent);
        std::cout.write(arr, remaining - sent) << std::endl;
        const ssize_t n = ::send(_s, arr, remaining - sent, 0);
        if (n <= 0) { return n; }
        sent += n;
    }
    return sent;
}

ssize_t Socket::receive(ByteBuffer *buffer) const
{
    if (buffer == nullptr) { throw std::invalid_argument("Buffer cannot be null"); }
    if (buffer->remaining() == 0) { throw std::invalid_argument("Buffer has no remaining bytes"); }
    if (!isValid()) { return -1; }
    const ssize_t byteCount = recv(_s, buffer->buffer(buffer->position()), buffer->remaining(), 0);
    if (byteCount > 0 && buffer != nullptr) { buffer->position(buffer->position() + byteCount); }
    return byteCount;
}

int Socket::shutdown(const int how) const
{
    if (!isValid()) { return 0; }
    return ::shutdown(_s, how);
}

int Socket::close()
{
    if (!isValid()) { return 0; }
    const int result = ::closeSocket(_s);
    _s = invalidSocket;
    return result;
}

int Socket::shutdownAndClose(const int how)
{
    const int result = shutdown(how);
    if (result < 0) { return result; }
    return close();
}

int Socket::setNonBlocking(const bool enabled)
{
    if (!checkValidAndCreate()) { return lastError(); }
#ifdef _WIN32
    u_long mode = enabled ? 1 : 0;
    ioctlsocket(_s, FIONBIO, &mode);
#else
    int flags = fcntl(_s, F_GETFL, 0);
    if (enabled) { flags |= O_NONBLOCK; }
    else { flags &= ~O_NONBLOCK; }
    fcntl(_s, F_SETFL, flags);
#endif
    return 0;
}

int Socket::setNoDelay(const bool enabled)
{
    if (!checkValidAndCreate()) { return lastError(); }
    constexpr int yes = 1;
    constexpr int no = 0;
    return ::setsockopt(_s, IPPROTO_TCP, TCP_NODELAY, enabled ? &yes : &no, sizeof(yes));
}

int Socket::setKeepAlive(const bool enabled)
{
    if (!checkValidAndCreate()) { return lastError(); }
    constexpr int yes = 1;
    constexpr int no = 0;
    return ::setsockopt(_s, SOL_SOCKET, SO_KEEPALIVE, enabled ? &yes : &no, sizeof(yes));
}

int Socket::setReceiveTimeout(const int ms)
{
    if (!checkValidAndCreate()) { return lastError(); }
    const timeval tv{.tv_sec = static_cast<time_t>(ms / 1000), .tv_usec = ms % 1000 * 1000};
    return ::setsockopt(_s, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv));
}

int Socket::setSendTimeout(const int ms)
{
    if (!checkValidAndCreate()) { return lastError(); }
    const timeval tv{.tv_sec = static_cast<time_t>(ms / 1000), .tv_usec = ms % 1000 * 1000};
    return ::setsockopt(_s, SOL_SOCKET, SO_SNDTIMEO, &tv, sizeof(tv));
}

bool Socket::isValid() const { return _s != invalidSocket; }

int Socket::lastError() const
{
#ifdef _WIN32
    return WSAGetLastError();
#else
    return errno;
#endif
}
