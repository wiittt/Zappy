/*
** EPITECH PROJECT, 2026
** G-YEP-400-PAR-4-1-zappy-19 [WSL: Ubuntu]
** File description:
** Egg
*/

#ifndef EGG_HPP_
#define EGG_HPP_
#include <string>
#include <uuid/uuid.h>

namespace zappy {
class Egg {
    public:
        Egg();
        Egg(const std::string &teamName, size_t x, size_t y);
        ~Egg() = default;

        // Getters
        const std::string &getTeamName() const {return _teamName;}
        size_t getX() const {return _x;}
        size_t getY() const {return _y;}
        const std::string &getUuid() const {return _uuid;}

        // Setters
        void setTeamName(const std::string &teamName) {_teamName = teamName;}
        void setX(size_t x) {_x = x;}
        void setY(size_t y) {_y = y;}

    private:
        std::string _teamName;
        size_t _x;
        size_t _y;
        std::string _uuid;
};
}

#endif /* !EGG_HPP_ */
