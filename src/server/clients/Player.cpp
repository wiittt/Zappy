/*
** EPITECH PROJECT, 2026
** G-YEP-400-PAR-4-1-zappy-19 [WSL: Ubuntu]
** File description:
** Player
*/

#include "Player.hpp"

zappy::Player::Player() : _level(1), _x(0), _y(0), _teamName("None"), _fd(-1)
{
    setDirection(Direction::NORTH);
    _inventory["food"] = 10;
}

zappy::Player::Player(size_t x, size_t y, const std::string &teamName, int fd)
    : _level(1), _x(x), _y(y), _teamName(teamName), _fd(fd)
{
    setDirection(Direction::NORTH);
    _inventory["food"] = 10;
}


std::string zappy::Player::getInventory() const
{
    std::string inventory = "[food ";

    inventory += std::to_string(_inventory.at("food")) + ", sibur ";
    inventory += std::to_string(_inventory.at("sibur")) + ", phiras ";
    inventory += std::to_string(_inventory.at("phiras")) + ", linemate ";
    inventory += std::to_string(_inventory.at("linemate")) + ", deraumere ";
    inventory += std::to_string(_inventory.at("deraumere")) + ", mendiane ";
    inventory += std::to_string(_inventory.at("mendiane")) + ", thystame ";
    inventory += std::to_string((_inventory.at("thystame"))) + "]\n";
    return inventory;
}

void zappy::Player::removeCurrentCommand()
{
    if (!_currentCommand.empty())
        _currentCommand.clear();
}

void zappy::Player::addToInventory(const std::string &resource, int quantity)
{
    if (_inventory.find(resource) != _inventory.end())
        _inventory[resource] += quantity;
}

void zappy::Player::removeFromInventory(const std::string &resource, int quantity)
{
    if (_inventory.find(resource) != _inventory.end())
        _inventory[resource] -= quantity;
    if (_inventory[resource] < 0)
        _inventory[resource] = 0;
}

int zappy::Player::getItemQuantity(const std::string &item) const
{
    auto it = _inventory.find(item);

    if (it != _inventory.end())
        return it->second;
    return 0;
}