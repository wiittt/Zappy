/*
** EPITECH PROJECT, 2026
** G-YEP-400-PAR-4-1-zappy-19 [WSL: Ubuntu]
** File description:
** Tile
*/

#ifndef TILE_HPP_
#define TILE_HPP_
#include <string>

namespace zappy {
class Tile {
    public:
        Tile() : _x(0), _y(0), _food(0), _linemate(0), _deraumere(0),
            _sibur(0), _mendiane(0), _phiras(0), _thystame(0), _playersOnTile(0) {};
        Tile(size_t x, size_t y) : _x(x), _y(y), _food(0), _linemate(0),
            _deraumere(0), _sibur(0), _mendiane(0), _phiras(0), _thystame(0), _playersOnTile(0) {}
        ~Tile() = default;

        // Getters
        size_t getX() const {return _x;}
        size_t getY() const {return _y;}
        int getFood() const {return _food;}
        int getLinemate() const {return _linemate;}
        int getDeraumere() const {return _deraumere;}
        int getSibur() const {return _sibur;}
        int getMendiane() const {return _mendiane;}
        int getPhiras() const {return _phiras;}
        int getThystame() const {return _thystame;}
        int getPlayersOnTile() const {return _playersOnTile;}
        std::string getTileContent() const;

        // Setters
        void setX(size_t x) {_x = x;}
        void setY(size_t y) {_y = y;}
        void setFood(int food) {_food = food;}
        void setLinemate(int linemate) {_linemate = linemate;}
        void setDeraumere(int deraumere) {_deraumere = deraumere;}
        void setSibur(int sibur) {_sibur = sibur;}
        void setMendiane(int mendiane) {_mendiane = mendiane;}
        void setPhiras(int phiras) {_phiras = phiras;}
        void setThystame(int thystame) {_thystame = thystame;}
        void setPlayersOnTile(int playersOnTile) {_playersOnTile = playersOnTile;}

        // Add
        void addFood(int food) {_food += food;}
        void addLinemate(int linemate) {_linemate += linemate;}
        void addDeraumere(int deraumere) {_deraumere += deraumere;}
        void addSibur(int sibur) {_sibur += sibur;}
        void addMendiane(int mendiane) {_mendiane += mendiane;}
        void addPhiras(int phiras) {_phiras += phiras;}
        void addThystame(int thystame) {_thystame += thystame;}
        void addPlayersOnTile(int playersOnTile) {_playersOnTile += playersOnTile;}

        // Remove
        void removeFood(int food) {_food -= food;}
        void removeLinemate(int linemate) {_linemate -= linemate;}
        void removeDeraumere(int deraumere) {_deraumere -= deraumere;}
        void removeSibur(int sibur) {_sibur -= sibur;}
        void removeMendiane(int mendiane) {_mendiane -= mendiane;}
        void removePhiras(int phiras) {_phiras -= phiras;}
        void removeThystame(int thystame) {_thystame -= thystame;}
        void removePlayersOnTile(int playersOnTile) {_playersOnTile -= playersOnTile;}

    private:
        size_t _x;
        size_t _y;
        int _food;
        int _linemate;
        int _deraumere;
        int _sibur;
        int _mendiane;
        int _phiras;
        int _thystame;
        int _playersOnTile;
};
}

#endif /* !TILE_HPP_ */
