/*
** EPITECH PROJECT, 2026
** G-YEP-400-PAR-4-1-zappy-19 [WSL: Ubuntu]
** File description:
** Team
*/

#include "Team.hpp"

void zappy::Team::subMaxPlayers(int playerNb)
{
    _maxPlayers -= playerNb;
    if (_maxPlayers < 0)
        _maxPlayers = 0;
}

void zappy::Team::subCurrentPlayers(int currentPlayers)
{
    _currentPlayers -= currentPlayers;
    if (_currentPlayers < 0)
        _currentPlayers = 0;
}

std::string zappy::Team::popEgg()
{
    std::string eggUuid = _eggs.back().getUuid();
    
    _eggs.pop_back();
    return eggUuid;
}