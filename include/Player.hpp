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
        int getFood() const {return _food;}
        int getLinemate() const {return _linemate;}
        int getDeraumere() const {return _deraumere;}
        int getSibur() const {return _sibur;}
        int getMendiane() const {return _mendiane;}
        int getPhiras() const {return _phiras;}
        int getThystame() const {return _thystame;}
        std::string getInventory() const;
        int getInActionTimer() const {return _inActionTimer;}
        Direction getDirection() const {return _direction;}
        const std::string &getCurrentAction() const {return _currentAction;}
        int getActionDuration() const {return _actionduration;}
        int getFd() const {return _fd;}
        std::chrono::steady_clock::time_point getNextHungerTime() const {return _nextHungerTime;}
        bool getIsBusy() const {return _isBusy;}
        std::chrono::steady_clock::time_point getActionEndTime() const {return _actionEndTime;}

        // Setters
        void setLevel(size_t level) {_level = level;}
        void setX(size_t x) {_x = x;}
        void setY(size_t y) {_y = y;}
        void setTeamName(const std::string &teamName) {_teamName = teamName;}
        void setFood(int food) {_food = food;}
        void setLinemate(int linemate) {_linemate = linemate;}
        void setDeraumere(int deraumere) {_deraumere = deraumere;}
        void setSibur(int sibur) {_sibur = sibur;}
        void setMendiane(int mendiane) {_mendiane = mendiane;}
        void setPhiras(int phiras) {_phiras = phiras;}
        void setThystame(int thystame) {_thystame = thystame;}
        void setInActionTimer(int inActionTime) {_inActionTimer = inActionTime;}
        void setActionDuration(int actionDuration) {_actionduration = actionDuration;}
        void setDirection(Direction direction) {_direction = direction;}
        void setNextHungerTime(std::chrono::steady_clock::time_point nextHungerTime) {_nextHungerTime = nextHungerTime;}

        // Add
        void addFood(int food) {_food += food;}
        void addLinemate(int linemate) {_linemate += linemate;}
        void addDeraumere(int deraumere) {_deraumere += deraumere;}
        void addSibur(int sibur) {_sibur += sibur;}
        void addMendiane(int mendiane) {_mendiane += mendiane;}
        void addPhiras(int phiras) {_phiras += phiras;}
        void addThystame(int thystame) {_thystame += thystame;}

        // Utils
        void processAction();

    private:
        size_t _level;
        size_t _x;
        size_t _y;
        Direction _direction;
        std::string _teamName;
        int _fd;
        int _food;
        int _linemate;
        int _deraumere;
        int _sibur;
        int _mendiane;
        int _phiras;
        int _thystame;
        int _inActionTimer;
        std::string _currentAction;
        int _actionduration;
        bool _isBusy = false;
        std::chrono::steady_clock::time_point _actionEndTime;
        std::vector<std::string> _currentCommand;
        std::chrono::steady_clock::time_point _nextHungerTime;
};
}

#endif /* !PLAYER_HPP_ */
