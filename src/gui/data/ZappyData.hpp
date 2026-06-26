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
        GAME,
        WIN_SCREEN
    };

    enum class SoundType {
        BROADCAST,
        INCANTATION,
        DEATH,
        WIN
    };
    struct BroadcastEvent {
        int playerId;
        float lifetime;
        std::string message;
    };
    struct Settings {
        int windowWidth = 1920;
        int windowHeight = 1080;
        int targetFps = 120;
        bool isFullscreen = false;
        bool pendingResolutionChange = false;
        float cameraSensitivity = 0.1f;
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
        bool isIncanting = false;
        bool isKicked = false;
    };

    struct Tile {
        int x = 0;
        int y = 0;
        Inventory resources;
    };

    struct Egg {
        int id = 0;
        int playerId = 0;
        int x = 0;
        int y = 0;
    };

    struct GameState {
        int mapWidth = 0;
        int mapHeight = 0;
        std::vector<Tile> map;
        std::map<int, Player> players;
        int timeUnit = 1;
        bool isRunning = true;
        std::vector<std::string> teamNames;
        std::map<int, Egg> eggs;
        std::string winningTeam = "";
        std::vector<std::string> serverMessages;
        std::vector<BroadcastEvent> broadcasts;

        int selectedPlayerId = -1;
        int selectedTileX = -1;
        int selectedTileY = -1;

        bool pendingTimeUpdate = false;
        int newTime = 0;

        std::vector<int> pendingPlvRequests;
        bool pendingPinRequest = false;
        int pinTargetId = -1;
        int lastSelectedPlayerId = -1;

        AppScreen currentScreen = AppScreen::MENU;
        Settings settings;
        bool showFOV = false;

        std::vector<SoundType> pendingSounds;
    };
}

#endif /* !ZAPPYDATA_HPP_ */
