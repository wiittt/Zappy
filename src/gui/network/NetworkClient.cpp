/*
** EPITECH PROJECT, 2025
** G-YEP-400-PAR-4-1-zappy-19
** File description:
** NetworkClient.cpp
*/

#include <iostream>
#include <fcntl.h>
#include <netdb.h>
#include <arpa/inet.h>
#include <stdexcept>
#include "NetworkClient.hpp"
#include "Utils.hpp"

namespace zappy::gui::network {

NetworkClient::NetworkClient() : connected_(false)
{
}

NetworkClient::~NetworkClient()
{
    disconnect();
}

void NetworkClient::connect(const std::string& host, int port)
{
    struct hostent* serverInfo = gethostbyname(host.c_str());
    if (!serverInfo) {
        throw std::runtime_error("Host resolution failed");
    }

    char ipStr[INET_ADDRSTRLEN];
    inet_ntop(AF_INET, serverInfo->h_addr, ipStr, INET_ADDRSTRLEN);

    socket_.create();
    socket_.connect(ipStr, port);

    int flags = fcntl(socket_.getFd(), F_GETFL, 0);
    fcntl(socket_.getFd(), F_SETFL, flags | O_NONBLOCK);
    
    connected_ = true;
}

void NetworkClient::disconnect()
{
    socket_.close();
    connected_ = false;
}

void NetworkClient::send(const std::string& message)
{
    if (connected_ && socket_.getFd() >= 0) {
        socket_.write(message);
    }
}

void NetworkClient::sendMsz()
{
    if (connected_ && socket_.getFd() >= 0) {
        socket_.write("msz\n");
        std::cout << BLUE_TXT << "[NetworkClient] Sent msz\n" << RESET_TXT;
    }
}

void NetworkClient::sendMct()
{
    if (connected_ && socket_.getFd() >= 0) {
        socket_.write("mct\n");
        std::cout << BLUE_TXT << "[NetworkClient] Sent mct\n" << RESET_TXT;
    }
}

void NetworkClient::update()
{
    if (!connected_ || socket_.getFd() < 0)
        return;

    struct pollfd pfd{};
    pfd.fd = socket_.getFd();
    pfd.events = POLLIN;

    if (poll(&pfd, 1, 0) > 0) {
        handleInput(pfd);
        handleErrors(pfd);
    }
}

void NetworkClient::handleInput(const struct pollfd& pfd)
{
    if (pfd.revents & POLLIN) {
        char tBuf[4096];
        int recvd = socket_.read(tBuf, sizeof(tBuf));
        
        if (recvd > 0) {
            bufferIn_.append(tBuf, recvd);
            processBuffer();
        } else if (recvd == 0) {
            connected_ = false;
        }
    }
}

void NetworkClient::handleErrors(const struct pollfd& pfd)
{
    if (pfd.revents & (POLLERR | POLLHUP | POLLNVAL)) {
        connected_ = false;
    }
}

void NetworkClient::processBuffer()
{
    size_t pos;
    while ((pos = bufferIn_.find('\n')) != std::string::npos) {
        std::string msg = bufferIn_.substr(0, pos);
        bufferIn_.erase(0, pos + 1);
        
        if (!msg.empty() && msg.back() == '\r') {
            msg.pop_back();
        }
        if (!msg.empty()) {
            messages_.push(msg); 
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
