/*
** EPITECH PROJECT, 2025
** G-YEP-400-PAR-4-1-zappy-19
** File description:
** NetworkClient.hpp
*/

#ifndef NETWORKCLIENT_HPP_
#define NETWORKCLIENT_HPP_

#include "INetworkClient.hpp"
#include "Socket.hpp" // Inclusion de la classe Socket de l'équipe serveur
#include <string>
#include <queue>
#include <poll.h>

namespace zappy::gui::network {
    class NetworkClient : public INetworkClient {
    public:
        NetworkClient();
        ~NetworkClient() override;

        void connect(const std::string& host, int port) override;
        void disconnect() override;
        void send(const std::string& message) override;
        void sendMsz() override;
        void sendMct() override;
        void update() override;
        std::optional<std::string> extractMessage() override;
        bool isConnected() const override;

    private:
        void handleInput(const struct pollfd& pfd);
        void handleErrors(const struct pollfd& pfd);
        void processBuffer();

        server::Socket socket_;
        bool connected_;
        std::string bufferIn_;
        std::queue<std::string> messages_;
    };
}

#endif /* !NETWORKCLIENT_HPP_ */
