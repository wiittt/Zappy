/*
** EPITECH PROJECT, 2025
** G-YEP-400-PAR-4-1-zappy-19
** File description:
** ProtocolManager.cpp
*/

#include <iostream>
#include <raylib.h>
#include "Utils.hpp"
#include "ProtocolManager.hpp"

namespace zappy::gui::protocol {

ProtocolManager::ProtocolManager()
{
    commandMap_["msz"] = &ProtocolManager::handleMsz;
    commandMap_["bct"] = &ProtocolManager::handleBct;
    commandMap_["pnw"] = &ProtocolManager::handlePnw;
    commandMap_["pdi"] = &ProtocolManager::handlePdi;
    commandMap_["ppo"] = &ProtocolManager::handlePpo;
}

void ProtocolManager::processMessage(const std::string& message, data::GameState& gameState)
{
    std::istringstream iss(message);
    std::string cmd;
    iss >> cmd;
    
    std::cout << GREEN_TXT << "[Protocol] Received command: " << cmd << '\n' << RESET_TXT;
    auto it = commandMap_.find(cmd);
    
    if (it != commandMap_.end()) {
        (this->*(it->second))(iss, gameState);
    } else {
        std::cerr << YELLOW_TXT << "[Protocol] Undefined command : " << cmd << '\n';
        std::cout << RESET_TXT;
    }
}

void ProtocolManager::handleMsz(std::istringstream& iss, data::GameState& gameState)
{
    iss >> gameState.mapWidth >> gameState.mapHeight;
    
    gameState.map.clear();
    gameState.map.resize(gameState.mapWidth * gameState.mapHeight);
    
    for (int y = 0; y < gameState.mapHeight; ++y) {
        for (int x = 0; x < gameState.mapWidth; ++x) {
            int index = y * gameState.mapWidth + x;
            gameState.map[index].x = x;
            gameState.map[index].y = y;
        }
    }
}

void ProtocolManager::handlePdi(std::istringstream& iss, data::GameState& gameState)
{
    std::string idStr;
    iss >> idStr;
    
    if (!idStr.empty() && idStr[0] == '#') {
        int id = std::stoi(idStr.substr(1));
        gameState.players.erase(id);
    } else if (!idStr.empty()) {
        int id = std::stoi(idStr);
        gameState.players.erase(id);
    }
}

void ProtocolManager::handleBct(std::istringstream& iss, data::GameState& gameState)
{
    int x = 0;
    int y = 0;
    iss >> x >> y;
    
    if (x >= 0 && x < gameState.mapWidth && y >= 0 && y < gameState.mapHeight) {
        int index = y * gameState.mapWidth + x;
        iss >> gameState.map[index].resources.food
            >> gameState.map[index].resources.linemate
            >> gameState.map[index].resources.deraumere
            >> gameState.map[index].resources.sibur
            >> gameState.map[index].resources.mendiane
            >> gameState.map[index].resources.phiras
            >> gameState.map[index].resources.thystame;
    }
}

void ProtocolManager::handlePnw(std::istringstream& iss, data::GameState& gameState)
{
    data::Player p;
    std::string idStr;
    
    iss >> idStr >> p.x >> p.y >> p.orientation >> p.level >> p.teamName;
    
    if (!idStr.empty() && idStr[0] == '#') {
        p.id = std::stoi(idStr.substr(1));
    } else if (!idStr.empty()) {
        p.id = std::stoi(idStr);
    }
    gameState.players[p.id] = p;
}

void ProtocolManager::handlePpo(std::istringstream& iss, data::GameState& gameState)
{
    std::string idStr;
    int x = 0;
    int y = 0;
    int orientation = 1;
    
    iss >> idStr >> x >> y >> orientation;
    
    int id = -1;
    if (!idStr.empty() && idStr[0] == '#') {
        id = std::stoi(idStr.substr(1));
    } else if (!idStr.empty()) {
        id = std::stoi(idStr);
    }
    
    if (id != -1 && gameState.players.find(id) != gameState.players.end()) {
        gameState.players[id].x = x;
        gameState.players[id].y = y;
        gameState.players[id].orientation = orientation;
    }
}

}
