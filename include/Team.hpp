/*
** EPITECH PROJECT, 2026
** G-YEP-400-PAR-4-1-zappy-19 [WSL: Ubuntu]
** File description:
** Team
*/

#ifndef TEAM_HPP_
#define TEAM_HPP_
#include <string>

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

        // Setters
        void setName(const std::string &name) {_name = name;}
        void setMaxPlayers(int maxPlayers) {_maxPlayers = maxPlayers;}
        void setCurrentPlayers(int currentPlayers) {_currentPlayers = currentPlayers;}

        // Add
        void addCurrentPlayers(int currentPlayers) {_currentPlayers += currentPlayers;}
        void addMaxPlayers(int playerNb) {_maxPlayers += playerNb;}

        // Substract
        void subCurrentPlayers(int currentPlayers);
        void subMaxPlayers(int playerNb);

    private:
        std::string _name;
        int _maxPlayers;
        int _currentPlayers;
};
}

#endif /* !TEAM_HPP_ */
