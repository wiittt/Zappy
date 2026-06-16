/*
** EPITECH PROJECT, 2025
** G-YEP-400-PAR-4-1-zappy-19
** File description:
** ProtocolManager.hpp
*/

#ifndef PROTOCOLMANAGER_HPP_
#define PROTOCOLMANAGER_HPP_

#include "IProtocolManager.hpp"
#include <sstream>

namespace zappy::gui::protocol {
    class ProtocolManager : public IProtocolManager {
    public:
        void processMessage(const std::string& message, data::GameState& gameState) override;
        
    private:
        void handleMsz(std::istringstream &iss, data::GameState &gameState);
        void handleBct(std::istringstream &iss, data::GameState &gameState);
        void handlePnw(std::istringstream &iss, data::GameState &gameState);
        
    };
}

#endif /* !PROTOCOLMANAGER_HPP_ */
