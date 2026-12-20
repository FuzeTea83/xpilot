#include "Socket.hpp"

#include <unistd.h>

Socket::Socket()
{
#ifdef _WIN32
    _s = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
#else
    _s = socket(AF_INET, SOCK_STREAM, 0);
    constexpr int yes = 1;
    setsockopt(_s, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof(yes));
#endif
}

Socket::~Socket() { if (!closed) { close(); } }

Socket::Socket(Socket &&other) noexcept : _s(other._s), closed(other.closed) { other.closed = true; }

Socket &Socket::operator=(Socket &&other) noexcept
{
    if (this != &other)
    {
        _s = other._s;
        closed = other.closed;
        other.closed = true;
    }
    return *this;
}

int Socket::bind(sockaddr_in *addr) const
{
#ifdef _WIN32
    return ::bind(_s, (SOCKADDR *) addr, sizeof(*addr));
#else
    return ::bind(_s, reinterpret_cast<sockaddr *>(addr), sizeof(*addr));
#endif
}

int Socket::listen() const
{
#ifdef _WIN32
    return ::listen(_s, SOMAXCONN);
#else
    return ::listen(_s, 5);
#endif
}

Socket Socket::accept() const { return Socket(::accept(_s, nullptr, nullptr)); }

int Socket::connect(sockaddr_in *addr) const
{
#ifdef _WIN32
    return ::connect(_s, (SOCKADDR *) addr, sizeof(*addr));
#else
    return ::connect(_s, reinterpret_cast<sockaddr *>(addr), sizeof(*addr));
#endif
}

void Socket::send(ByteBuffer *buffer) const
{
    const uint16_t remaining = buffer->remaining();
    ::send(_s, buffer->getRelative<char>(remaining), remaining, 0);
}

ssize_t Socket::receive(ByteBuffer *buffer) const
{
    const ssize_t byteCount = recv(_s, buffer->buffer(buffer->position()), buffer->remaining(), 0);
    if (byteCount > 0) { buffer->position(buffer->position() + byteCount); }
    return byteCount;
}

void Socket::close()
{
    if (closed) { return; }
#ifdef _WIN32
    closesocket(_s);
#else
    ::close(_s);
#endif
    closed = true;
}
