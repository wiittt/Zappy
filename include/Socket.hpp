/*
** EPITECH PROJECT, 2026
** G-YEP-400-PAR-4-1-zappy-19
** File description:
** Socket
*/

#ifndef SOCKET_HPP
#define SOCKET_HPP

#include <string>
#include <cstddef>

namespace server {

class Socket {
public:
    Socket() noexcept;
    ~Socket();
    Socket(const Socket &) = delete;
    Socket &operator=(const Socket &) = delete;
    Socket(Socket &&other) noexcept;
    Socket &operator=(Socket &&other) noexcept;

    void create();
    void setReuseAddr();
    void bind(int port);
    void bind(const std::string &ip, int port);
    void listen();
    Socket accept(std::string &clientIp) const;
    Socket accept() const;
    void connect(const std::string &ip, int port);
    int read(char *buf, std::size_t size) const;
    void write(const std::string &msg) const;
    void write(const char *data, std::size_t size) const;
    void close();
    int getFd() const noexcept;
    int getLocalPort() const;

private:
    int _fd;
};

}

#endif /* !SOCKET_HPP */
