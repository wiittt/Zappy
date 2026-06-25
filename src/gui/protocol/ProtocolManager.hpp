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
        int extractId(const std::string& str);
        void updateTileResource(data::GameState& gameState, int playerId, int resourceId, bool isTaking);

        void handleMsz(std::istringstream &iss, data::GameState &gameState);
        void handleBct(std::istringstream &iss, data::GameState &gameState);
        void handlePnw(std::istringstream &iss, data::GameState &gameState);
        void handlePdi(std::istringstream &iss, data::GameState &gameState);
        void handlePpo(std::istringstream &iss, data::GameState &gameState);
        void handleTna(std::istringstream &iss, data::GameState &gameState);
        void handlePlv(std::istringstream &iss, data::GameState &gameState);
        void handlePin(std::istringstream &iss, data::GameState &gameState);
        void handleEnw(std::istringstream &iss, data::GameState &gameState);
        void handleEbo(std::istringstream &iss, data::GameState &gameState);
        void handleEdi(std::istringstream &iss, data::GameState &gameState);
        void handleEht(std::istringstream &iss, data::GameState &gameState);
        void handleSgt(std::istringstream &iss, data::GameState &gameState);
        void handleSst(std::istringstream &iss, data::GameState &gameState);
        void handleSeg(std::istringstream &iss, data::GameState &gameState);
        void handleSmg(std::istringstream &iss, data::GameState &gameState);
        void handlePex(std::istringstream &iss, data::GameState &gameState);
        void handlePbc(std::istringstream &iss, data::GameState &gameState);
        void handlePdr(std::istringstream &iss, data::GameState &gameState);
        void handlePgt(std::istringstream &iss, data::GameState &gameState);
        void handlePic(std::istringstream &iss, data::GameState &gameState);
        void handlePie(std::istringstream &iss, data::GameState &gameState);
        void handlePfk(std::istringstream &iss, data::GameState &gameState);
        void handleSuc(std::istringstream &iss, data::GameState &gameState);
        void handleSbp(std::istringstream &iss, data::GameState &gameState);

        using CommandHandler = void (ProtocolManager::*)(std::istringstream&, data::GameState&);
        std::unordered_map<std::string, CommandHandler> commandMap_;
    };
}

#endif /* !PROTOCOLMANAGER_HPP_ */
