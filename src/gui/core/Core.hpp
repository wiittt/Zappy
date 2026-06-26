/*
** EPITECH PROJECT, 2025
** G-YEP-400-PAR-4-1-zappy-19
** File description:
** Core.hpp
*/

#ifndef CORE_HPP_
#define CORE_HPP_

#include <memory>
#include <string>
#include "../network/INetworkClient.hpp"
#include "../protocol/IProtocolManager.hpp"
#include "../graphics/IRenderer.hpp"
#include "../data/ZappyData.hpp"

namespace zappy::gui::core {
    class Core {
    public:
        Core(std::unique_ptr<network::INetworkClient> netObj,
             std::unique_ptr<protocol::IProtocolManager> protoObj,
             std::unique_ptr<graphics::IRenderer> rendObj);
        
        void run(const std::string& host, int port);

    private:
        std::unique_ptr<network::INetworkClient> network_;
        std::unique_ptr<protocol::IProtocolManager> protocol_;
        std::unique_ptr<graphics::IRenderer> renderer_;
        data::GameState gameState_;
        bool graphicSent_ = false;

        void loadConfig();
        void saveConfig();
    };
}

#endif /* !CORE_HPP_ */
