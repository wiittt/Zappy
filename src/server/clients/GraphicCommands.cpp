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
    message += std::to_string(tile.getResourceQuantity("phiras")) + " ";
    message += std::to_string(tile.getResourceQuantity("thystame")) + " ";
    message += std::to_string(tile.getResourceQuantity("egg")) + "\n";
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
        message += std::to_string(it.second.getResourceQuantity("phiras")) + " ";
        message += std::to_string(it.second.getResourceQuantity("thystame")) + " ";
        message += std::to_string(it.second.getResourceQuantity("egg")) + "\n";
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

std::string zappy::GraphicCommands::ppo(const zappy::Player &player) const
{
    std::string message = "ppo #" + std::to_string(player.getFd());

    message += " " + std::to_string(player.getX());
    message += " " + std::to_string(player.getY());
    message += " " + std::to_string(player.getDirection());
    message += "\n";    
    return message;
}        

std::string zappy::GraphicCommands::plv(const zappy::Player &player) const
{
    std::string message = "plv #" + std::to_string(player.getFd());

    message += " " + std::to_string(player.getLevel());
    message += "\n";    
    return message;
}        

std::string zappy::GraphicCommands::pin(const zappy::Player &player) const
{
    std::string message = "pin #" + std::to_string(player.getFd());

    message += " ";
    message += std::to_string(player.getItemQuantity("food")) + " ";
    message += std::to_string(player.getItemQuantity("linemate")) + " ";
    message += std::to_string(player.getItemQuantity("deraumere")) + " ";
    message += std::to_string(player.getItemQuantity("sibur")) + " ";
    message += std::to_string(player.getItemQuantity("mendiane")) + " ";
    message += std::to_string(player.getItemQuantity("phiras")) + " ";
    message += std::to_string(player.getItemQuantity("thystame")) + "\n";
    return message;
}

std::string zappy::GraphicCommands::pbc(const int pFd, const std::string &text) const
{
    std::string message = "pbc #" + std::to_string(pFd);

    message += " ";
    message += text + "\n";
    return message;
}

std::string zappy::GraphicCommands::sgt(const int f) const
{
    std::string message = "sgt " + std::to_string(f);

    message += "\n";
    return message;
}

std::string zappy::GraphicCommands::edi(const std::string &eggId) const
{
    std::string message = "edi #" + eggId;

    message += "\n";
    return message;
}

std::string zappy::GraphicCommands::pfk(const zappy::Player &player) const
{
    std::string message = "pfk #" + std::to_string(player.getFd());

    message += "\n";
    return message;
}

std::string zappy::GraphicCommands::pdr(const zappy::Player &player,
    const std::string &ressource) const
{
    std::string message = "pdr #" + std::to_string(player.getFd());

    message += " " + std::to_string(_ressouceNb.at(ressource));
    message += "\n";
    return message;
}

std::string zappy::GraphicCommands::pgt(const zappy::Player &player,
    const std::string &ressource) const
{
    std::string message = "pgt #" + std::to_string(player.getFd());

    message += " " + std::to_string(_ressouceNb.at(ressource));
    message += "\n";
    return message;
}

std::string zappy::GraphicCommands::enw(const zappy::Egg &egg,
    const zappy::Player &player) const
{
    std::string message = "enw #" + egg.getUuid();

    message += " #" + std::to_string(player.getFd());
    message += " " + std::to_string(egg.getX());
    message += " " + std::to_string(egg.getY());
    message += "\n";
    return message;
}

std::string zappy::GraphicCommands::pex(const zappy::Player &player) const
{
    std::string message = "pex #" + std::to_string(player.getFd());

    message += "\n";
    return message;
}

std::string zappy::GraphicCommands::pic(size_t x, size_t y, size_t lvl, std::unordered_map<int, zappy::Player> players) const
{
    std::string message = "pic " + std::to_string(x) + " " + std::to_string(y) 
        + " " + std::to_string(lvl);
    
    for (const auto& p : players) {
        if (p.second.getX() == x && p.second.getY() == y && p.second.getLevel() == lvl)
            message += " #" + std::to_string(p.first);
    }
    message += "\n";
    return message;
}

std::string zappy::GraphicCommands::pie(size_t x, size_t y, char R) const
{
    std::string message = "pie " + std::to_string(x) + " " + std::to_string(y) 
        + " " + R + "\n";

    return message;
}