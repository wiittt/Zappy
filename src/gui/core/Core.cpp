/*
** EPITECH PROJECT, 2025
** G-YEP-400-PAR-4-1-zappy-19
** File description:
** Core.cpp
*/

#include "Core.hpp"

namespace zappy::gui::core {

Core::Core(std::unique_ptr<network::INetworkClient> netObj,
           std::unique_ptr<protocol::IProtocolManager> protoObj,
           std::unique_ptr<graphics::IRenderer> rendObj)
    : network_(std::move(netObj)), protocol_(std::move(protoObj)), renderer_(std::move(rendObj))
{
}

void Core::run(const std::string& host, int port)
{
    network_->connect(host, port);
    renderer_->init(gameState_.settings.windowWidth, gameState_.settings.windowHeight, "Zappy GUI");
    bool isAuthentified = false;
    bool isMszSent = false;
    bool isMctSent = false;

    while (!renderer_->shouldClose() && gameState_.isRunning) {
        network_->update();
        if (isAuthentified && !isMszSent) {
            network_->send("msz\n");
            isMszSent = true;
        }
        while (auto msg = network_->extractMessage()) {
            if (*msg == "WELCOME") {
                network_->send("GRAPHIC\n");
                isAuthentified = true;
                continue;
            }
            protocol_->processMessage(*msg, gameState_);
            if (!isMctSent && msg->find("msz") == 0) {
                network_->send("mct\n");
                isMctSent = true;
            }
        }
        renderer_->draw(gameState_);
    }
    renderer_->close();
    network_->disconnect();
}

}
