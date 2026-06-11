/*
** EPITECH PROJECT, 2025
** G-YEP-400-PAR-4-1-zappy-19
** File description:
** ProtocolManager.cpp
*/

#include "ProtocolManager.hpp"
#include <sstream>

namespace zappy::gui::protocol {

void ProtocolManager::processMessage(const std::string& message, data::GameState& gameState)
{
    std::istringstream iss(message);
    std::string cmd;
    iss >> cmd;
    
    if (cmd == "msz") {
        iss >> gameState.mapWidth >> gameState.mapHeight;
    }
}

}
