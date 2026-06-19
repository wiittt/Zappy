/*
** EPITECH PROJECT, 2026
** G-YEP-400-PAR-4-1-zappy-19 [WSL: Ubuntu]
** File description:
** PlayerCommands
*/

#ifndef PLAYERCOMMANDS_HPP_
#define PLAYERCOMMANDS_HPP_

#include <string>
#include <map>
#include "Player.hpp"
#include "Tile.hpp"
#include "Client.hpp"
#include <utility>
#include <unordered_map>
#include <Egg.hpp>
#include <Team.hpp>
#include <vector>

namespace zappy {
class PlayerCommands {
    public:
        PlayerCommands();
        ~PlayerCommands() = default;

        // Player Commands
        std::string forward(Player &player, size_t mapWidth, size_t mapHeight,
            std::map<std::pair<size_t, size_t>, Tile> &tiles);
        std::string right(Player &player);
        std::string left(Player &player);
        std::string look(const Player &player, size_t mapWidth, size_t mapHeight, std::map<std::pair<size_t, size_t>, Tile> &tiles);
        std::pair<std::pair<int, int>, std::pair<int, int>> getViewVectors(Direction direction) const;
        std::string inventory(const Player player);
        std::string broadcast(const Player player, const std::string &text,
            std::unordered_map<int, server::Client> &_clients,
            std::unordered_map<int, zappy::Player> &_players,
            size_t mapWidth, size_t mapHeight);
        std::string fork(const Player &player,
            std::vector<zappy::Egg> &eggs,
            std::unordered_map<std::string, zappy::Team> &teams);
        std::string eject(const Player &player,
            std::map<std::pair<size_t, size_t>, zappy::Tile> &tiles,
            std::unordered_map<int, server::Client> &_clients,
            std::unordered_map<int, zappy::Player> &_players, size_t mapWidth, size_t mapHeight);
        std::string takeObject(Player &player, const std::string &object, zappy::Tile &tile);
        std::string setObject(Player &player, const std::string &object, zappy::Tile &tile);
        std::string incantation(const Player &player);
        size_t getTrajectory(const zappy::Player &target, size_t broadCasterX,
            size_t broadCasterY, size_t mapWidth, size_t mapHeight);

    private:
        std::map<std::pair<int, int>, size_t> _Kdirection;
};
}

#endif /* !PLAYERCOMMANDS_HPP_ */
