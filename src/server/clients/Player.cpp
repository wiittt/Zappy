/*
** EPITECH PROJECT, 2026
** G-YEP-400-PAR-4-1-zappy-19 [WSL: Ubuntu]
** File description:
** Player
*/

#include "Player.hpp"

zappy::Player::Player() : _level(1), _x(0), _y(0), _teamName("None"), _fd(-1), _food(10),
    _linemate(0), _deraumere(0), _sibur(0), _mendiane(0), _phiras(0), _thystame(0)
{
}

zappy::Player::Player(size_t x, size_t y, const std::string &teamName, int fd)
    : _level(1), _x(x), _y(y), _teamName(teamName), _fd(fd), _food(10), _linemate(0),
    _deraumere(0), _sibur(0), _mendiane(0), _phiras(0), _thystame(0)
{
}


std::string zappy::Player::getInventory() const
{
    std::string inventory = "[food ";

    inventory += std::to_string(_food) + ", sibur ";
    inventory += std::to_string(_sibur) + ", phiras ";
    inventory += std::to_string(_phiras) + ", linemate ";
    inventory += std::to_string(_linemate) + ", deraumere ";
    inventory += std::to_string(_deraumere) + ", mendiane ";
    inventory += std::to_string(_mendiane) + ", thystame ";
    inventory += std::to_string(_thystame) + "]\n";
    return inventory;
}

void zappy::Player::processAction()
{
    if (_currentAction.empty() || _actionduration <= 0)
        return;
    if (_inActionTimer > 0) {
        _inActionTimer -= _actionduration;
        if (_inActionTimer <= 0) {
            _inActionTimer = 0;
            _currentAction.clear();
            _actionduration = 0;
        }
        return;
    }
    _currentAction.clear();
    _actionduration = 0;
    _inActionTimer = 0;
}