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
#include <unordered_map>

namespace zappy::gui::protocol {
    class ProtocolManager : public IProtocolManager {
    public:
        ProtocolManager();
        void processMessage(const std::string& message, data::GameState& gameState) override;
        
    private:
        void handleMsz(std::istringstream &iss, data::GameState &gameState);
        void handleBct(std::istringstream &iss, data::GameState &gameState);
        void handlePnw(std::istringstream &iss, data::GameState &gameState);
        void handlePdi(std::istringstream &iss, data::GameState &gameState);
        void handlePpo(std::istringstream &iss, data::GameState &gameState);

        using CommandHandler = void (ProtocolManager::*)(std::istringstream&, data::GameState&);
        std::unordered_map<std::string, CommandHandler> commandMap_;
    };
}

#endif /* !PROTOCOLMANAGER_HPP_ */
