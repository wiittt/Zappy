/*
** EPITECH PROJECT, 2026
** G-YEP-400-PAR-4-1-zappy-19 [WSL: Ubuntu]
** File description:
** Tile
*/

#include "Tile.hpp"

std::string zappy::Tile::getTileContent() const
{
    std::string content;

    for (int i = 0; i < _food; i++)
        content += "food ";
    for (int i = 0; i < _linemate; i++)
         content += "linemate ";
    for (int i = 0; i < _deraumere; i++)
         content += "deraumere ";
    for (int i = 0; i < _sibur; i++)
         content += "sibur ";
    for (int i = 0; i < _mendiane; i++)
         content += "mendiane ";
    for (int i = 0; i < _phiras; i++)
         content += "phiras ";
    for (int i = 0; i < _thystame; i++)
         content += "thystame ";
    for (int i = 0; i < _playersOnTile; i++)
         content += "player ";
    if (!content.empty() && content.back() == ' ')
        content.pop_back();
   return content;
}