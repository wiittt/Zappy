/*
** EPITECH PROJECT, 2026
** G-YEP-400-PAR-4-1-zappy-19 [WSL: Ubuntu]
** File description:
** Player
*/

#ifndef PLAYER_HPP_
#define PLAYER_HPP_
#include <string>

namespace zappy {
class Player {
    public:
        Player();
        Player(size_t x, size_t y, const std::string &teamName = "None");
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
        const std::string &getCurrentAction() const {return _currentAction;}
        int getActionDuration() const {return _actionduration;}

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

        // Add
        void addFood(int food) {_food += food;}
        void addLinemate(int linemate) {_linemate += linemate;}
        void addDeraumere(int deraumere) {_deraumere += deraumere;}
        void addSibur(int sibur) {_sibur += sibur;}
        void addMendiane(int mendiane) {_mendiane += mendiane;}
        void addPhiras(int phiras) {_phiras += phiras;}
        void addThystame(int thystame) {_thystame += thystame;}

        // Utils
        void processAction() {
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

    private:
        size_t _level;
        size_t _x;
        size_t _y;
        std::string _teamName;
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
};
}

#endif /* !PLAYER_HPP_ */
