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

    while (!renderer_->shouldClose() && gameState_.isRunning) {
        if (graphicSent_) {
            network_->requestInitialData();
            graphicSent_ = false;
        }
        network_->update();
        if (gameState_.pendingTimeUpdate) {
            network_->send("sst " + std::to_string(gameState_.newTime) + "\n");
            gameState_.pendingTimeUpdate = false;
        }
        if (gameState_.pendingPinRequest) {
            network_->send("pin #" + std::to_string(gameState_.pinTargetId) + "\n");
            gameState_.pendingPinRequest = false;
        }
        if (!gameState_.pendingPlvRequests.empty()) {
            for (int id : gameState_.pendingPlvRequests) {
                network_->send("plv #" + std::to_string(id) + "\n");
            }
            gameState_.pendingPlvRequests.clear();
        }
        while (auto msg = network_->extractMessage()) {
            if (*msg == "WELCOME") {
                network_->send("GRAPHIC\n");
                graphicSent_ = true;
                continue;
            }
            protocol_->processMessage(*msg, gameState_);
        }
        renderer_->draw(gameState_);
    }
    renderer_->close();
    network_->disconnect();
}

}
