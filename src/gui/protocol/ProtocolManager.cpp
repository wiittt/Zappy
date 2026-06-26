/*
** EPITECH PROJECT, 2025
** G-YEP-400-PAR-4-1-zappy-19
** File description:
** ProtocolManager.cpp
*/

#include <iostream>
#include <raylib.h>
#include <algorithm>
#include "Utils.hpp"
#include "ProtocolManager.hpp"

namespace zappy::gui::protocol {

int ProtocolManager::extractId(const std::string& str)
{
    try {
        if (!str.empty() && str[0] == '#')
            return std::stoi(str.substr(1));
        if (!str.empty())
            return std::stoi(str);
    } catch (...) {
        return -1;
    }
    return -1;
}

ProtocolManager::ProtocolManager()
{
    commandMap_["msz"] = &ProtocolManager::handleMsz;
    commandMap_["bct"] = &ProtocolManager::handleBct;
    commandMap_["pnw"] = &ProtocolManager::handlePnw;
    commandMap_["pdi"] = &ProtocolManager::handlePdi;
    commandMap_["ppo"] = &ProtocolManager::handlePpo;
    commandMap_["tna"] = &ProtocolManager::handleTna;
    commandMap_["plv"] = &ProtocolManager::handlePlv;
    commandMap_["pin"] = &ProtocolManager::handlePin;
    commandMap_["enw"] = &ProtocolManager::handleEnw;
    commandMap_["ebo"] = &ProtocolManager::handleEbo;
    commandMap_["eht"] = &ProtocolManager::handleEht;
    commandMap_["edi"] = &ProtocolManager::handleEdi;
    commandMap_["sgt"] = &ProtocolManager::handleSgt;
    commandMap_["sst"] = &ProtocolManager::handleSst;
    commandMap_["seg"] = &ProtocolManager::handleSeg;
    commandMap_["smg"] = &ProtocolManager::handleSmg;
    commandMap_["pex"] = &ProtocolManager::handlePex;
    commandMap_["pbc"] = &ProtocolManager::handlePbc;
    commandMap_["pdr"] = &ProtocolManager::handlePdr;
    commandMap_["pgt"] = &ProtocolManager::handlePgt;
    commandMap_["pic"] = &ProtocolManager::handlePic;
    commandMap_["pie"] = &ProtocolManager::handlePie;
    commandMap_["pfk"] = &ProtocolManager::handlePfk;
    commandMap_["suc"] = &ProtocolManager::handleSuc;
    commandMap_["sbp"] = &ProtocolManager::handleSbp;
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
    int id = extractId(idStr);

    gameState.serverMessages.push_back("Player #" + std::to_string(id) + " died.");
    if (id != -1)
        gameState.players.erase(id);
    gameState.pendingSounds.push_back(data::SoundType::DEATH);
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
    p.id = extractId(idStr);
    if (p.id != -1)
        gameState.players[p.id] = p;
}

void ProtocolManager::handlePpo(std::istringstream& iss, data::GameState& gameState)
{
    std::string idStr;
    int x = 0;
    int y = 0;
    int orientation = 1;
    
    iss >> idStr >> x >> y >> orientation;
    int id = extractId(idStr);
    if (id != -1 && gameState.players.find(id) != gameState.players.end()) {
        gameState.players[id].x = x;
        gameState.players[id].y = y;
        gameState.players[id].orientation = orientation;
    }
}

void ProtocolManager::handleTna(std::istringstream& iss, data::GameState& gameState)
{
    std::string teamName;
    iss >> teamName;
    if (!teamName.empty())
    {
        gameState.teamNames.push_back(teamName);
    }
}

void ProtocolManager::handlePlv(std::istringstream& iss, data::GameState& gameState)
{
    std::string idStr;
    int level = 1;
    iss >> idStr >> level;
    int id = extractId(idStr);
    if (id != -1 && gameState.players.find(id) != gameState.players.end()) {
        gameState.players[id].level = level;
    }
}

void ProtocolManager::handlePin(std::istringstream& iss, data::GameState& gameState)
{
    std::string idStr;
    int x;
    int y;
    iss >> idStr >> x >> y;
    int id = extractId(idStr);
    if (id != -1 && gameState.players.find(id) != gameState.players.end()) {
        iss >> gameState.players[id].inventory.food
            >> gameState.players[id].inventory.linemate
            >> gameState.players[id].inventory.deraumere
            >> gameState.players[id].inventory.sibur
            >> gameState.players[id].inventory.mendiane
            >> gameState.players[id].inventory.phiras
            >> gameState.players[id].inventory.thystame;
    }
}

void ProtocolManager::handleEnw(std::istringstream& iss, data::GameState& gameState)
{
    std::string eggIdStr;
    std::string playerIdStr;
    int x;
    int y;
    iss >> eggIdStr >> playerIdStr >> x >> y;
    int eggId = extractId(eggIdStr);
    if (eggId != -1) {
        gameState.eggs[eggId] = {eggId, extractId(playerIdStr), x, y};
    }
}

void ProtocolManager::handleEbo(std::istringstream& iss, data::GameState& gameState)
{
    std::string eggIdStr;
    iss >> eggIdStr;
    gameState.eggs.erase(extractId(eggIdStr));
}

void ProtocolManager::handleEdi(std::istringstream& iss, data::GameState& gameState)
{
    std::string eggIdStr;
    iss >> eggIdStr;
    gameState.eggs.erase(extractId(eggIdStr));
}

void ProtocolManager::handleEht(std::istringstream& iss, data::GameState& gameState)
{
    std::string eggIdStr;
    iss >> eggIdStr;
    gameState.serverMessages.push_back("Egg #" + std::to_string(extractId(eggIdStr)) + " hatched");
}

void ProtocolManager::handleSgt(std::istringstream& iss, data::GameState& gameState)
{
    iss >> gameState.timeUnit;
}

void ProtocolManager::handleSst(std::istringstream& iss, data::GameState& gameState)
{
    iss >> gameState.timeUnit;
}

void ProtocolManager::handleSeg(std::istringstream& iss, data::GameState& gameState)
{
    iss >> gameState.winningTeam;
    gameState.pendingSounds.push_back(data::SoundType::WIN);
}

void ProtocolManager::handleSmg(std::istringstream& iss, data::GameState& gameState)
{
    std::string msg;
    std::getline(iss >> std::ws, msg);
    if (!msg.empty())
        gameState.serverMessages.push_back(msg);
}

void ProtocolManager::handlePex(std::istringstream& iss, data::GameState& gameState)
{
    std::string idStr;
    iss >> idStr;
    int expellerId = extractId(idStr);

    if (expellerId != -1 && gameState.players.find(expellerId) != gameState.players.end()) {
        int ex = gameState.players[expellerId].x;
        int ey = gameState.players[expellerId].y;
        for (auto& [id, player] : gameState.players) {
            if (id != expellerId && player.x == ex && player.y == ey) {
                player.isKicked = true;
            }
        }
    }
    gameState.serverMessages.push_back("Player #" + std::to_string(expellerId) + " expelled neighbours");
}

void ProtocolManager::handlePbc(std::istringstream& iss, data::GameState& gameState)
{
    std::string idStr;
    std::string msg;
    iss >> idStr;
    std::getline(iss >> std::ws, msg);
    gameState.serverMessages.push_back("Player #" + std::to_string(extractId(idStr)) + " broadcasted: " + msg);
    gameState.broadcasts.push_back({extractId(idStr), 0.0f, msg});
    gameState.pendingSounds.push_back(data::SoundType::BROADCAST);
}

void ProtocolManager::handlePdr(std::istringstream& iss, data::GameState& gameState)
{
    static constexpr const char* names[] = {"food", "linemate", "deraumere", "sibur", "mendiane", "phiras", "thystame"};
    std::string idStr;
    int i = 0;
    iss >> idStr >> i;
    int id = extractId(idStr);
    const char* res = (i >= 0 && i <= 6) ? names[i] : "unknown";
    updateTileResource(gameState, id, i, false);
    gameState.serverMessages.push_back("Player #" + std::to_string(id) + " dropped resource " + res);
}

void ProtocolManager::handlePgt(std::istringstream& iss, data::GameState& gameState)
{
    static constexpr const char* names[] = {"food", "linemate", "deraumere", "sibur", "mendiane", "phiras", "thystame"};
    std::string idStr;
    int i = 0;
    iss >> idStr >> i;
    int id = extractId(idStr);
    const char* res = (i >= 0 && i <= 6) ? names[i] : "unknown";
    updateTileResource(gameState, id, i, true);
    gameState.serverMessages.push_back("Player #" + std::to_string(id) + " picked resource " + res);
}

void ProtocolManager::handlePfk(std::istringstream& iss, data::GameState& gameState)
{
    std::string idStr;
    iss >> idStr;
    gameState.serverMessages.push_back("Player #" + std::to_string(extractId(idStr)) + " is laying an egg");
}

void ProtocolManager::updateTileResource(data::GameState& gameState, int playerId, int resourceId, bool isTaking)
{
    if (playerId == -1 || resourceId < 0 || resourceId > 6)
        return;
    auto it = gameState.players.find(playerId);
    if (it == gameState.players.end())
        return;
    int index = it->second.y * gameState.mapWidth + it->second.x;
    if (index < 0 || index >= static_cast<int>(gameState.map.size()))
        return;
    auto& tileInv = gameState.map[index].resources;
    int* tileFields[] = {&tileInv.food, &tileInv.linemate, &tileInv.deraumere, &tileInv.sibur, &tileInv.mendiane, &tileInv.phiras, &tileInv.thystame};
    auto& playerInv = it->second.inventory;
    int* playerFields[] = {&playerInv.food, &playerInv.linemate, &playerInv.deraumere, &playerInv.sibur, &playerInv.mendiane, &playerInv.phiras, &playerInv.thystame};
    if (isTaking && *tileFields[resourceId] > 0) {
        --(*tileFields[resourceId]);
        ++(*playerFields[resourceId]);
    } else if (!isTaking && *playerFields[resourceId] > 0) {
        ++(*tileFields[resourceId]);
        --(*playerFields[resourceId]);
    }
}

void ProtocolManager::handlePic(std::istringstream& iss, data::GameState& gameState)
{
    int x = 0;
    int y = 0;
    int level = 1;
    iss >> x >> y >> level; 
    std::string idStr;
    while (iss >> idStr) {
        int id = extractId(idStr);
        if (id != -1 && gameState.players.find(id) != gameState.players.end()) {
            gameState.players[id].isIncanting = true;
        }
    }
    if (std::find(gameState.pendingSounds.begin(), gameState.pendingSounds.end(), data::SoundType::INCANTATION) == gameState.pendingSounds.end()) {
        gameState.pendingSounds.push_back(data::SoundType::INCANTATION);
    }
}

void ProtocolManager::handlePie(std::istringstream& iss, data::GameState& gameState)
{
    int x = 0;
    int y = 0;
    char result = ' ';
    iss >> x >> y >> result;
    
    for (auto& [id, player] : gameState.players) {
        if (player.x == x && player.y == y) {
            player.isIncanting = false;
            gameState.pendingPlvRequests.push_back(id);
        }
    }
}

void ProtocolManager::handleSuc(std::istringstream&, data::GameState& gameState)
{
    gameState.serverMessages.push_back("Unknown command");
}

void ProtocolManager::handleSbp(std::istringstream&, data::GameState& gameState)
{
    gameState.serverMessages.push_back("Command parameter");
}

}
