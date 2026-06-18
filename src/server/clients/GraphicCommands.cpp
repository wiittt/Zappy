/*
** EPITECH PROJECT, 2026
** G-YEP-400-PAR-4-1-zappy-19 [WSL: Ubuntu]
** File description:
** GraphicCommands
*/

#include "GraphicCommands.hpp"

std::string zappy::GraphicCommands::msz(size_t width, size_t height) const
{
    std::string message = "msz " + std::to_string(width) + " " + std::to_string(height) + "\n";
    
    return message;
}

std::string zappy::GraphicCommands::bct(const zappy::Tile &tile) const
{
    std::string message = "bct " + std::to_string(tile.getX()) + " "
        + std::to_string(tile.getY()) + " ";

    message += std::to_string(tile.getResourceQuantity("food")) + " ";
    message += std::to_string(tile.getResourceQuantity("linemate")) + " ";
    message += std::to_string(tile.getResourceQuantity("deraumere")) + " ";
    message += std::to_string(tile.getResourceQuantity("sibur")) + " ";
    message += std::to_string(tile.getResourceQuantity("mendiane")) + " ";
    message += std::to_string(tile.getResourceQuantity("thystame")) + "\n";
    return message;
}

std::string zappy::GraphicCommands::mct(const std::map<std::pair<size_t, size_t>, zappy::Tile> &tiles) const
{
    std::string message;

    for (auto &it : tiles) {
        message += "bct ";
        message += std::to_string(it.second.getX()) + " " + std::to_string(it.second.getY()) + " ";
        message += std::to_string(it.second.getResourceQuantity("food")) + " ";
        message += std::to_string(it.second.getResourceQuantity("linemate")) + " ";
        message += std::to_string(it.second.getResourceQuantity("deraumere")) + " ";
        message += std::to_string(it.second.getResourceQuantity("sibur")) + " ";
        message += std::to_string(it.second.getResourceQuantity("mendiane")) + " ";
        message += std::to_string(it.second.getResourceQuantity("thystame")) + "\n";
    }
    return message;
}

std::string zappy::GraphicCommands::tna(std::vector<std::string> &teamNames) const
{
    std::string message;

    for (auto &it : teamNames)
        message += "tna " + it + "\n";
    return message;
}

std::string zappy::GraphicCommands::pnw(const zappy::Player &player) const
{
    std::string message = "pnw #" + std::to_string(player.getFd());

    message += " " + std::to_string(player.getX());
    message += " " + std::to_string(player.getY());
    message += " " + std::to_string(player.getDirection());
    message += " " + std::to_string(player.getLevel());
    message += " " + player.getTeamName() + "\n";
    return message;
}

std::string zappy::GraphicCommands::pdi(const zappy::Player &player) const
{
    std::string message = "pdi #" + std::to_string(player.getFd());

    message += "\n";
    return message;
}