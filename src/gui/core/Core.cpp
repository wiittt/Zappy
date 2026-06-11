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
    renderer_->init(800, 600, "Zappy GUI");

    while (!renderer_->shouldClose() && gameState_.isRunning) {
        network_->update();
        while (auto msg = network_->extractMessage()) {
            protocol_->processMessage(*msg, gameState_);
        }
        renderer_->draw(gameState_);
    }

    renderer_->close();
    network_->disconnect();
}

}
