/*
** EPITECH PROJECT, 2026
** G-YEP-400-PAR-4-1-zappy-19 [WSL: Ubuntu]
** File description:
** Client
*/

#ifndef CLIENT_HPP_
#define CLIENT_HPP_
#include <string>
#include "Socket.hpp"
#include <deque>
#include <vector>

namespace server {
class Client {
    public:
        Client() = default;
        Client(const std::string &team, int fd) : _team(team), _fd(fd) {};
        ~Client() = default;

        // Getters
        const std::string &getClientTeam() const { return _team;}
        std::deque<std::vector<std::string>> &getCmdBuffer() {return _cmdBuffer;}
        int getFd() const {return _fd;}
        server::Socket &getSocket() { return _socket; }

        // Setters
        void setClientTeam(const std::string &team) { _team = team;}
        void setSocket(server::Socket &socket) { _socket = std::move(socket); }
        void setfd(int fd) {_fd = fd;}

        // Utils
        void addToBuffer(std::vector<std::string> &cmdVec);

    private:
        std::string _team;
        server::Socket _socket;
        std::deque<std::vector<std::string>> _cmdBuffer;
        int _fd;
};
}

#endif /* !CLIENT_HPP_ */
