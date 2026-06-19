/*
** EPITECH PROJECT, 2026
** G-YEP-400-PAR-4-1-zappy-19 [WSL: Ubuntu]
** File description:
** GraphicCommands
*/

#ifndef GRAPHICCOMMANDS_HPP_
#define GRAPHICCOMMANDS_HPP_
#include <string>
#include <unordered_map>
#include "Tile.hpp"
#include <map>
#include "Client.hpp"
#include "Team.hpp"
#include <vector>
#include "Player.hpp"

namespace zappy {
class GraphicCommands {
    public:
        GraphicCommands() = default;
        ~GraphicCommands() = default;

        std::string msz(size_t width, size_t height) const;
        std::string bct(const zappy::Tile &tile) const;
        std::string mct(const std::map<std::pair<size_t, size_t>, zappy::Tile> &tiles) const;
        std::string tna(std::vector<std::string> &teamNames) const;
        std::string pnw(const zappy::Player &player) const;
        std::string pdi(const zappy::Player &player) const;
        std::string ppo(const zappy::Player &player) const;
        std::string plv(const zappy::Player &player) const;
        std::string pin(const zappy::Player &player) const;
        std::string pbc(const int pFd, const std::string &text) const;
        std::string sgt(const int f) const;
};
}

#endif /* !GRAPHICCOMMANDS_HPP_ */
