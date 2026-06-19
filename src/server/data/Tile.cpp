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
     if (!contentStr.empty() && contentStr.back() == ' ')
          contentStr.pop_back();
     return contentStr;
}

int zappy::Tile::getResourceQuantity(const std::string &resource) const
{
    auto it = _content.find(resource);
    if (it != _content.end())
        return it->second;
    return 0;
}
