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
    const Player &player, const std::unordered_map<int, zappy::Player> &players,
    zappy::Tile &tile)
{
    auto it = _incantationRequirements.find(level);
    if (it == _incantationRequirements.end())
        return false;
    for (const auto &requirement : it->second) {
        if (requirement.first == "player") {
            if (getNbSameLevelPlayers(player, players) < requirement.second)
                return false;
        } else if (tile.getResourceQuantity(requirement.first) < requirement.second)
            return false;
    }
    return true;
}


// Retire les ressources nécessaires à l'incantation de la Tile (2ème check)
bool zappy::PlayerCommands::removeTileResourcesForIncantation(zappy::Tile &tile,
    size_t level, zappy::Player &player, const std::unordered_map<int, zappy::Player> &players)
{
    if (!RequirementsForIncantation(level, player, players, tile))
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