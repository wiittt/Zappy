/*
** EPITECH PROJECT, 2026
** G-YEP-400-PAR-4-1-zappy-19 [WSL: Ubuntu]
** File description:
** Player
*/

#include "Player.hpp"

zappy::Player::Player() : _level(1), _x(0), _y(0), _teamName("None"), _food(10),
    _linemate(0), _deraumere(0), _sibur(0), _mendiane(0), _phiras(0), _thystame(0)
{
}

zappy::Player::Player(size_t x, size_t y, const std::string &teamName)
    : _level(1), _x(x), _y(y), _teamName(teamName), _food(10), _linemate(0),
    _deraumere(0), _sibur(0), _mendiane(0), _phiras(0), _thystame(0)
{
}


std::string zappy::Player::getInventory() const
{
    std::string inventory = "[food ";

    inventory += _food + ", sibur ";
    inventory += _sibur + ", phiras ";
    inventory += _phiras + ", linemate ";
    inventory += _linemate + ", deraumere ";
    inventory += _deraumere + ", mendiane ";
    inventory += _mendiane + ", thystame ";
    inventory += _thystame + "]\n";
    return inventory;
}
