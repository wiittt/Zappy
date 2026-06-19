/*
** EPITECH PROJECT, 2025
** G-YEP-400-PAR-4-1-zappy-19
** File description:
** ZappyData.hpp
*/

#ifndef ZAPPYDATA_HPP_
#define ZAPPYDATA_HPP_

#include <vector>
#include <string>
#include <map>

namespace zappy::gui::data {

    enum class AppScreen {
        MENU,
        SETTINGS,
        GAME
    };
    struct Inventory {
        int food = 0;
        int linemate = 0;
        int deraumere = 0;
        int sibur = 0;
        int mendiane = 0;
        int phiras = 0;
        int thystame = 0;
    };

    struct Player {
        int id = 0;
        int x = 0;
        int y = 0;
        int orientation = 1;
        int level = 1;
        std::string teamName;
        Inventory inventory;
    };

    struct Tile {
        int x = 0;
        int y = 0;
        Inventory resources;
    };

    struct GameState {
        int mapWidth = 0;
        int mapHeight = 0;
        std::vector<Tile> map;
        std::map<int, Player> players;
        int timeUnit = 1;
        bool isRunning = true;
        AppScreen currentScreen = AppScreen::MENU;
    };
}

#endif /* !ZAPPYDATA_HPP_ */
