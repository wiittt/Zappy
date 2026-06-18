/*
** EPITECH PROJECT, 2025
** G-YEP-400-PAR-4-1-zappy-19
** File description:
** NetworkClient.cpp
*/

#include <iostream>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>
#include <netdb.h>
#include <poll.h>
#include <stdexcept>
#include "Utils.hpp"
#include "NetworkClient.hpp"

namespace zappy::gui::network {

NetworkClient::NetworkClient() : socketFd_(-1), connected_(false)
{
}

NetworkClient::~NetworkClient()
{
    disconnect();
}

void NetworkClient::connect(const std::string& host, int port)
{
    socketFd_ = socket(AF_INET, SOCK_STREAM, 0);
    if (socketFd_ < 0)
        throw std::runtime_error("Socket creation failed");

    struct hostent* server = gethostbyname(host.c_str());
    if (!server)
        throw std::runtime_error("Host resolution failed");

    struct sockaddr_in serv_addr{};
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(port);
    serv_addr.sin_addr.s_addr = *(long*)(server->h_addr);

    if (::connect(socketFd_, (struct sockaddr*)&serv_addr, sizeof(serv_addr)) < 0) {
        throw std::runtime_error("Connection failed");
    }

    int flags = fcntl(socketFd_, F_GETFL, 0);
    fcntl(socketFd_, F_SETFL, flags | O_NONBLOCK);
    connected_ = true;
}

void NetworkClient::disconnect()
{
    if (socketFd_ >= 0) {
        close(socketFd_);
        socketFd_ = -1;
    }
    connected_ = false;
}

void NetworkClient::send(const std::string& message)
{
    bufferOut_ += message;
}

void NetworkClient::update()
{
    if (!connected_ || socketFd_ < 0)
        return;

    struct pollfd pfd{};
    pfd.fd = socketFd_;
    pfd.events = POLLIN | (bufferOut_.empty() ? 0 : POLLOUT);

    if (poll(&pfd, 1, 0) > 0) {
        if (pfd.revents & POLLOUT) {
            ssize_t sent = ::send(socketFd_, bufferOut_.c_str(), bufferOut_.size(), 0);
            if (sent > 0)
                bufferOut_.erase(0, sent);
            else if
                (sent < 0) connected_ = false;
        }
        if (pfd.revents & POLLIN) {
            char tBuf[4096];
            ssize_t recvd = ::recv(socketFd_, tBuf, sizeof(tBuf), 0);
            if (recvd > 0) {
                bufferIn_.append(tBuf, recvd);
                size_t pos;
                while ((pos = bufferIn_.find('\n')) != std::string::npos) {
                    std::string msg = bufferIn_.substr(0, pos);
                    bufferIn_.erase(0, pos + 1);
                    if (!msg.empty() && msg.back() == '\r')
                        msg.pop_back();
                    if (msg == "WELCOME") {
                        std::cout << BLUE_TXT << "[NetworkClient] Received WELCOME\n" << std::endl;
                        send("GRAPHIC\n");
                        std::cout << BLUE_TXT << "[NetworkClient] Sent GRAPHIC\n" << std::endl;
                        send("msz\n");
                        std::cout << BLUE_TXT << "[NetworkClient] Sent msz\n" << std::endl;
                        send("mct\n");
                        std::cout << BLUE_TXT << "[NetworkClient] Sent mct\n" << std::endl;
                        std::cout << RESET_TXT;
                    } else {
                        messages_.push(msg);
                    }
                }
            } else if (recvd == 0) {
                connected_ = false;
            }
        }
        if (pfd.revents & (POLLERR | POLLHUP | POLLNVAL)) {
            connected_ = false;
        }
    }
}

std::optional<std::string> NetworkClient::extractMessage()
{
    if (messages_.empty())
        return std::nullopt;
    std::string msg = messages_.front();
    messages_.pop();
    return msg;
}

bool NetworkClient::isConnected() const
{
    return connected_;
}

}
