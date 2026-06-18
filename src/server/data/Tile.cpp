/*
** EPITECH PROJECT, 2026
** G-YEP-400-PAR-4-1-zappy-19 [WSL: Ubuntu]
** File description:
** Tile
*/

#include "Tile.hpp"

std::string zappy::Tile::getTileContent() const
{
     std::string contentStr;

     for (auto &it : _content) {
          for (double quantity = it.second; quantity > 0; quantity--)
               contentStr += it.first + " ";
     }
     if (contentStr.back() == ' ')
          contentStr.pop_back();
     return contentStr;
}
