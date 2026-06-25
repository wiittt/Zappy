/*
** EPITECH PROJECT, 2026
** G-YEP-400-PAR-4-1-zappy-19 [WSL: Ubuntu]
** File description:
** Player
*/

#ifndef PLAYER_HPP_
#define PLAYER_HPP_
#include <string>
#include <chrono>
#include <vector>
#include "unordered_map"

enum Direction {
    NORTH,
    EAST,
    SOUTH,
    WEST
};

namespace zappy {
class Player {
    public:
        Player();
        Player(size_t x, size_t y, const std::string &teamName = "None", int fd = -1);
        ~Player() = default;

         // Getters
        size_t getLevel() const {return _level;}
        size_t getX() const {return _x;}
        size_t getY() const {return _y;}
        const std::string &getTeamName() const {return _teamName;}
        std::string getInventory() const;
        std::unordered_map<std::string, int> getInventoryMap() const {return _inventory;}
        int getItemQuantity(const std::string &item) const;
        Direction getDirection() const {return _direction;}
        int getFd() const {return _fd;}
        std::chrono::steady_clock::time_point getNextHungerTime() const {return _nextHungerTime;}
        bool getIsBusy() const {return _isBusy;}
        std::chrono::steady_clock::time_point getActionEndTime() const {return _actionEndTime;}
        std::vector<std::string> getCurrentCommand() const {return _currentCommand;}

        // Setters
        void setLevel(size_t level) {_level = level;}
        void setX(size_t x) {_x = x;}
        void setY(size_t y) {_y = y;}
        void setTeamName(const std::string &teamName) {_teamName = teamName;}
        void setDirection(Direction direction) {_direction = direction;}
        void setNextHungerTime(std::chrono::steady_clock::time_point nextHungerTime) {_nextHungerTime = nextHungerTime;}
        void setIsBusy(bool isBusy) {_isBusy = isBusy;}
        void setActionEndTime(std::chrono::steady_clock::time_point actionEndTime) {_actionEndTime = actionEndTime;}
        void setCurrentCommand(const std::vector<std::string> &currentCommand) {_currentCommand = currentCommand;}

        // Add
        void addToInventory(const std::string &resource, int quantity);

        // Remove
        void removeCurrentCommand();
        void removeFromInventory(const std::string &resource, int quantity);


    private:
        size_t _level;
        size_t _x;
        size_t _y;
        Direction _direction;
        std::string _teamName;
        int _fd;
        std::unordered_map<std::string, int> _inventory = {
            {"food", 0},
            {"linemate", 0},
            {"deraumere", 0},
            {"sibur", 0},
            {"mendiane", 0},
            {"phiras", 0},
            {"thystame", 0}
        };
        bool _isBusy = false;
        std::chrono::steady_clock::time_point _actionEndTime;
        std::vector<std::string> _currentCommand;
        std::chrono::steady_clock::time_point _nextHungerTime;
};
}

#endif /* !PLAYER_HPP_ */
