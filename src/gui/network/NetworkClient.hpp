/*
** EPITECH PROJECT, 2025
** G-YEP-400-PAR-4-1-zappy-19
** File description:
** NetworkClient.hpp
*/

#ifndef NETWORKCLIENT_HPP_
#define NETWORKCLIENT_HPP_

#include "INetworkClient.hpp"
#include <string>
#include <queue>

namespace zappy::gui::network {
    class NetworkClient : public INetworkClient {
    public:
        NetworkClient();
        ~NetworkClient() override;

        void connect(const std::string& host, int port) override;
        void disconnect() override;
        void send(const std::string& message) override;
        void update() override;
        std::optional<std::string> extractMessage() override;
        bool isConnected() const override;

    private:
        int socketFd_;
        bool connected_;
        std::string bufferIn_;
        std::string bufferOut_;
        std::queue<std::string> messages_;
    };
}

#endif /* !NETWORKCLIENT_HPP_ */
