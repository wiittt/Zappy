/*
** EPITECH PROJECT, 2025
** G-YEP-400-PAR-4-1-zappy-19
** File description:
** ProtocolManager.hpp
*/

#ifndef PROTOCOLMANAGER_HPP_
#define PROTOCOLMANAGER_HPP_

#include "IProtocolManager.hpp"

namespace zappy::gui::protocol {
    class ProtocolManager : public IProtocolManager {
    public:
        void processMessage(const std::string& message, data::GameState& gameState) override;
    };
}

#endif /* !PROTOCOLMANAGER_HPP_ */
