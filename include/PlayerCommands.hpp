/*
** EPITECH PROJECT, 2026
** G-YEP-400-PAR-4-1-zappy-19 [WSL: Ubuntu]
** File description:
** PlayerCommands
*/

#ifndef PLAYERCOMMANDS_HPP_
#define PLAYERCOMMANDS_HPP_

#include <string>

namespace zappy {
class PlayerCommands {
    public:
        PlayerCommands() = default;
        ~PlayerCommands() = default;

        // Player Commands
        std::string forward(Player &player, size_t mapWidth, size_t mapHeight);
        std::string right(Player &player);
        std::string left(Player &player);
        void look(const Player player);
        std::string inventory(const Player player);
        void broadcast(const Player player, const std::string &text);
        void connectNbr(const Player player);
        void fork(const Player player);
        void eject(const Player player);
        void takeObject(const Player player, const std::string &object);
        void setObject(const Player player, const std::string &object);
        void incantation(const Player player);
};
}

#endif /* !PLAYERCOMMANDS_HPP_ */
