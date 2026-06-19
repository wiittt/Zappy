/*
** EPITECH PROJECT, 2026
** G-YEP-400-PAR-4-1-zappy-19
** File description:
** Socket
*/

#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>
#include <stdexcept>
#include "Socket.hpp"

namespace server {

Socket::Socket() noexcept : _fd(-1) {}

Socket::~Socket()
{
    close();
}

Socket::Socket(Socket &&other) noexcept : _fd(other._fd)
{
    other._fd = -1;
}

Socket &Socket::operator=(Socket &&other) noexcept
{
    if (this == &other)
        return *this;
    close();
    _fd = other._fd;
    other._fd = -1;
    return *this;
}

void Socket::create()
{
    _fd = socket(AF_INET, SOCK_STREAM, 0);
    if (_fd < 0)
        throw std::runtime_error("Socket creation failed");
}

void Socket::setReuseAddr()
{
    auto opt = 1;

    setsockopt(_fd, SOL_SOCKET, SO_REUSEADDR,
        &opt, sizeof(opt));
}

void Socket::bind(int port)
{
    sockaddr_in addr{};

    addr.sin_family = AF_INET;
    addr.sin_port = htons(static_cast<uint16_t>(port));
    addr.sin_addr.s_addr = INADDR_ANY;
    auto *sa = reinterpret_cast<sockaddr *>(&addr);
    if (::bind(_fd, sa, sizeof(addr)) < 0)
        throw std::runtime_error("Failed to bind");
}

void Socket::bind(const std::string &ip, int port)
{
    sockaddr_in addr{};

    addr.sin_family = AF_INET;
    addr.sin_port = htons(static_cast<uint16_t>(port));
    inet_pton(AF_INET, ip.c_str(), &addr.sin_addr);
    auto *sa = reinterpret_cast<sockaddr *>(&addr);
    if (::bind(_fd, sa, sizeof(addr)) < 0)
        throw std::runtime_error("Failed to bind");
}

void Socket::listen()
{
    if (::listen(_fd, SOMAXCONN) < 0)
        throw std::runtime_error("Failed to listen");
}

Socket Socket::accept(std::string &clientIp) const
{
    sockaddr_in addr{};
    auto len = static_cast<socklen_t>(sizeof(addr));
    Socket sock;

    sock._fd = ::accept(_fd,
        reinterpret_cast<sockaddr *>(&addr), &len);
    if (sock._fd < 0)
        return sock;
    char buf[INET_ADDRSTRLEN] = {0};
    inet_ntop(AF_INET, &addr.sin_addr, buf,
        INET_ADDRSTRLEN);
    clientIp = buf;
    return sock;
}

Socket Socket::accept() const
{
    Socket sock;

    sock._fd = ::accept(_fd, nullptr, nullptr);
    return sock;
}

void Socket::connect(const std::string &ip, int port)
{
    sockaddr_in addr{};

    addr.sin_family = AF_INET;
    addr.sin_port = htons(static_cast<uint16_t>(port));
    inet_pton(AF_INET, ip.c_str(), &addr.sin_addr);
    auto *sa = reinterpret_cast<sockaddr *>(&addr);
    if (::connect(_fd, sa, sizeof(addr)) < 0)
        throw std::runtime_error("Connect failed");
}

int Socket::read(char *buf, std::size_t size) const
{
    return static_cast<int>(::read(_fd, buf, size));
}

void Socket::write(const std::string &msg) const
{
    ::write(_fd, msg.c_str(), msg.size());
}

void Socket::write(const char *data, std::size_t size) const
{
    ::write(_fd, data, size);
}

void Socket::close()
{
    if (_fd != -1) {
        ::close(_fd);
        _fd = -1;
    }
}

int Socket::getFd() const noexcept
{
    return _fd;
}

int Socket::getLocalPort() const
{
    sockaddr_in addr{};
    auto len = static_cast<socklen_t>(sizeof(addr));

    getsockname(_fd,
        reinterpret_cast<sockaddr *>(&addr), &len);
    return ntohs(addr.sin_port);
}

}
