/*
** EPITECH PROJECT, 2026
** G-YEP-400-PAR-4-1-zappy-19 [WSL: Ubuntu]
** File description:
** Tile
*/

#ifndef TILE_HPP_
#define TILE_HPP_
#include <string>
#include <unordered_map>

namespace zappy {
class Tile {
    public:
        Tile() : _x(0), _y(0) {};
        Tile(size_t x, size_t y) : _x(x), _y(y) {}
        ~Tile() = default;

        // Getters
        size_t getX() const {return _x;}
        size_t getY() const {return _y;}
        std::string getTileContent() const;
        int getResourceQuantity(const std::string &resource) const;
        std::unordered_map<std::string, double> getContent() const {return _content;}

        // Setters
        void setX(size_t x) {_x = x;}
        void setY(size_t y) {_y = y;}
        void setContent(std::string contentName, double quantity) {_content[contentName] = quantity;}

        // Add
        void addContent(std::string contentName, double quantity) {_content[contentName] += quantity;}

        // Remove
        void removeContent(std::string contentName, double quantity) {_content[contentName] -= quantity;}

    private:
        size_t _x;
        size_t _y;
        std::unordered_map<std::string, double> _content = {
            {"player", 0.0},
            {"food", 0.0},
            {"linemate", 0.0},
            {"deraumere", 0.0},
            {"sibur", 0.0},
            {"mendiane", 0.0},
            {"phiras", 0.0},
            {"thystame", 0.0},
            {"egg", 0.0}
        };
};
}

#endif /* !TILE_HPP_ */
