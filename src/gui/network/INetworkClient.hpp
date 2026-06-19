/*
** EPITECH PROJECT, 2025
** G-YEP-400-PAR-4-1-zappy-19
** File description:
** INetworkClient.hpp
*/

#ifndef INETWORKCLIENT_HPP_
#define INETWORKCLIENT_HPP_

#include <string>
#include <optional>

namespace zappy::gui::network {
    class INetworkClient {
    public:
        virtual ~INetworkClient() = default;
        virtual void connect(const std::string& host, int port) = 0;
        virtual void disconnect() = 0;
        virtual void send(const std::string& message) = 0;
        virtual void sendMsz() = 0;
        virtual void sendMct() = 0;
        virtual void update() = 0;
        virtual std::optional<std::string> extractMessage() = 0;
        virtual bool isConnected() const = 0;
    };
}

#endif /* !INETWORKCLIENT_HPP_ */
