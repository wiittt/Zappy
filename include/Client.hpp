/*
** EPITECH PROJECT, 2026
** G-YEP-400-PAR-4-1-zappy-19 [WSL: Ubuntu]
** File description:
** Client
*/

#ifndef CLIENT_HPP_
#define CLIENT_HPP_
#include <uuid/uuid.h>
#include <string>
#include "Socket.hpp"

namespace server {
class Client {
    public:
        Client() = default;
        Client(const std::string &team) : _team(team) {
            uuid_t uuid;
            uuid_generate(uuid);
            char char_uuid[37];
            uuid_unparse(uuid, char_uuid);
            _id = std::string(char_uuid);
        }
        ~Client() = default;

        const std::string &getClientTeam() const { return _team;}
        std::string getClientId() const { return _id;}
        void setClientTeam(const std::string &team) { _team = team;}
        server::Socket &getSocket() { return _socket; }
        void setSocket(server::Socket &socket) { _socket = std::move(socket); }

    private:
        std::string _team;
        std::string _id;
        server::Socket _socket;
};
}

#endif /* !CLIENT_HPP_ */
