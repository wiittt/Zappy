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

namespace server {
class Client {
    public:
        Client() = default;
        Client(const std::string &team) : _team(team) {};
        ~Client() = default;

        const std::string &getClientTeam() const { return _team;}
       std::vector<std::vector<std::string>> &getCmdBuffer() {return _cmdBuffer;}


        void setClientTeam(const std::string &team) { _team = team;}
        server::Socket &getSocket() { return _socket; }
        
        void setSocket(server::Socket &socket) { _socket = std::move(socket); }

        void addToBuffer(std::vector<std::string> &cmdVec)
        {
            if (_cmdBuffer.size() >= 10)
                return;
            _cmdBuffer.push_back(cmdVec);
        }

    private:
        std::string _team;
        server::Socket _socket;
        std::vector<std::vector<std::string>> _cmdBuffer;
};
}

#endif /* !CLIENT_HPP_ */
