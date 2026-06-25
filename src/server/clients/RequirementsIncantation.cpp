/*
** EPITECH PROJECT, 2026
** G-YEP-400-PAR-4-1-zappy-19 [WSL: Ubuntu]
** File description:
** RequirementsIncantation
*/

#include "Server.hpp"
#include "Player.hpp"
#include "PlayerCommands.hpp"

int zappy::PlayerCommands::getNbSameLevelPlayers(const Player &player,
    const std::unordered_map<int, zappy::Player> &_players)
{
    size_t LevelPlayer = player.getLevel();
    int nbSameLevelPlayers = 0;
    size_t x = player.getX();
    size_t y = player.getY();

    for (const auto &players : _players) {
        if (LevelPlayer == players.second.getLevel() 
            && x == players.second.getX() && y == players.second.getY())
            nbSameLevelPlayers++;
    }
    return nbSameLevelPlayers;
}

bool zappy::PlayerCommands::RequirementsForIncantation(size_t level,
    const Player &player, const std::unordered_map<int, zappy::Player> &players)
{
    auto it = _incantationRequirements.find(level);
    if (it == _incantationRequirements.end())
        return false;
    for (const auto &requirement : it->second) {
        if (requirement.first == "player") {
            if (getNbSameLevelPlayers(player, players) < requirement.second)
                return false;
        } else if (player.getItemQuantity(requirement.first) < requirement.second)
            return false;
    }
    return true;
}

// Déposer les ressources nécessaires à l'incantation sur la Tile
void zappy::PlayerCommands::depositIncantationResources(Player &player, zappy::Tile &tile)
{
    size_t level = player.getLevel() + 1;
    auto it = _incantationRequirements.find(level);

    if (it == _incantationRequirements.end())
        return;
    for (const auto &requirement : it->second) {
        if (requirement.first == "player") {
            continue;
        } else {
            int quantity = requirement.second;
            player.removeFromInventory(requirement.first, quantity);
            tile.addContent(requirement.first, quantity);
        }
    }
    return;
}

// Vérifie si la Tile contient les ressources nécessaires à l'incantation
bool zappy::PlayerCommands::hasTileResourcesForIncantation(const zappy::Tile &tile, size_t level)
{
    auto it = _incantationRequirements.find(level);
    if (it == _incantationRequirements.end())
        return false;
    for (const auto &requirement : it->second) {
        if (requirement.first == "player") {
            continue;
        } else if (tile.getResourceQuantity(requirement.first) < requirement.second)
            return false;
    }
    return true;
}

// Retire les ressources nécessaires à l'incantation de la Tile (2ème check)
bool zappy::PlayerCommands::removeTileResourcesForIncantation(zappy::Tile &tile,
    size_t level, zappy::Player &player, const std::unordered_map<int, zappy::Player> &players)
{
    if (!hasTileResourcesForIncantation(tile, level)
        || (getNbSameLevelPlayers(player, players) < _incantationRequirements[level][0].second))
        return false;
    auto it = _incantationRequirements.find(level);

    if (it == _incantationRequirements.end())
        return false;
    for (const auto &requirement : it->second) {
        if (requirement.first == "player")
            continue;
        else
            tile.removeContent(requirement.first, requirement.second);
    }
    return true;
}