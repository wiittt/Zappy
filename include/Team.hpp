/*
** EPITECH PROJECT, 2026
** G-YEP-400-PAR-4-1-zappy-19 [WSL: Ubuntu]
** File description:
** Team
*/

#ifndef TEAM_HPP_
#define TEAM_HPP_
#include <string>
#include <vector>
#include "Egg.hpp"

namespace zappy {
class Team {
    public:
        Team() = default;
        Team(const std::string &name, int maxPlayers): _name(name), _maxPlayers(maxPlayers), _currentPlayers(0) {}
        ~Team() = default;

         // Getters
        const std::string &getName() const {return _name;}
        int getMaxPlayers() const {return _maxPlayers;}
        int getCurrentPlayers() const {return _currentPlayers;}
        std::vector<zappy::Egg> &getEggs() {return _eggs;}
        zappy::Egg &getLastEgg() {return _eggs.back();}
        int getFreeSlots() const {return _maxPlayers - _currentPlayers;}


        // Setters
        void setName(const std::string &name) {_name = name;}
        void setMaxPlayers(int maxPlayers) {_maxPlayers = maxPlayers;}
        void setCurrentPlayers(int currentPlayers) {_currentPlayers = currentPlayers;}

        // Add
        void addCurrentPlayers(int currentPlayers) {_currentPlayers += currentPlayers;}
        void addMaxPlayers(int playerNb) {_maxPlayers += playerNb;}
        void addEgg(size_t x, size_t y) {_eggs.push_back(zappy::Egg(_name, x, y));}

        // Substract
        void subCurrentPlayers(int currentPlayers);
        void subMaxPlayers(int playerNb);
        std::string popEgg();

    private:
        std::string _name;
        int _maxPlayers;
        int _currentPlayers;
        std::vector<zappy::Egg> _eggs;
};
}

#endif /* !TEAM_HPP_ */
