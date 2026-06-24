/*
** EPITECH PROJECT, 2026
** G-YEP-400-PAR-4-1-zappy-19 [WSL: Ubuntu]
** File description:
** RequirementsIncantation
*/

#include "Server.hpp"
#include "Player.hpp"
#include "PlayerCommands.hpp"

int zappy::PlayerCommands::getNbSameLevelPlayers(const Player &player, const std::unordered_map<int, zappy::Player> &_players)
{
    size_t LevelPlayer = player.getLevel();
    int nbSameLevelPlayers = 0;

    for (const auto &players : _players) {
        if (LevelPlayer == players.second.getLevel())
            nbSameLevelPlayers++;
    }
    return nbSameLevelPlayers;
}

// Requirements for incantation level 2

bool zappy::PlayerCommands::EnoughRessourcesLvl2(const Player &player)
{
    if (player.getItemQuantity("linemate") >= 1)
        return true;
    return false;
}

bool zappy::PlayerCommands::RequirementsIncantationLvl2(const Player &player, const std::unordered_map<int, zappy::Player> &_players)
{
    bool hasEnoughResources = EnoughRessourcesLvl2(player);
    int nbSameLevelPlayers = getNbSameLevelPlayers(player, _players);

    if (nbSameLevelPlayers >= 1 && hasEnoughResources)
        return true;
    return false;
}

// Requirements for incantation level 3

bool zappy::PlayerCommands::EnoughRessourcesLvl3(const Player &player)
{
    if (player.getItemQuantity("linemate") >= 1 && player.getItemQuantity("deraumere") >= 1 && player.getItemQuantity("sibur") >= 1)
        return true;
    return false;
}

bool zappy::PlayerCommands::RequirementsIncantationLvl3(const Player &player, const std::unordered_map<int, zappy::Player> &_players)
{
    bool hasEnoughResources = EnoughRessourcesLvl3(player);
    int nbSameLevelPlayers = getNbSameLevelPlayers(player, _players);

    if (nbSameLevelPlayers >= 2 && hasEnoughResources)
        return true;
    return false;
}

// Requirements for incantation level 4

bool zappy::PlayerCommands::EnoughRessourcesLvl4(const Player &player)
{
    if (player.getItemQuantity("linemate") >= 2 && player.getItemQuantity("sibur") >= 1 && player.getItemQuantity("phiras") >= 2)
        return true;
    return false;
}

bool zappy::PlayerCommands::RequirementsIncantationLvl4(const Player &player, const std::unordered_map<int, zappy::Player> &_players)
{
    bool hasEnoughResources = EnoughRessourcesLvl4(player);
    int nbSameLevelPlayers = getNbSameLevelPlayers(player, _players);

    if (nbSameLevelPlayers >= 2 && hasEnoughResources)
        return true;
    return false;
}

// Requirements for incantation level 5

bool zappy::PlayerCommands::EnoughRessourcesLvl5(const Player &player)
{
    if (player.getItemQuantity("linemate") >= 1 && player.getItemQuantity("deraumere") >= 1 && player.getItemQuantity("sibur") >= 2 && player.getItemQuantity("phiras") >= 1)
        return true;
    return false;
}

bool zappy::PlayerCommands::RequirementsIncantationLvl5(const Player &player, const std::unordered_map<int, zappy::Player> &_players)
{
    bool hasEnoughResources = EnoughRessourcesLvl5(player);
    int nbSameLevelPlayers = getNbSameLevelPlayers(player, _players);

    if (nbSameLevelPlayers >= 4 && hasEnoughResources)
        return true;
    return false;
}

// Requirements for incantation level 6

bool zappy::PlayerCommands::EnoughRessourcesLvl6(const Player &player)
{
    if (player.getItemQuantity("linemate") >= 1 && player.getItemQuantity("deraumere") >= 2 && player.getItemQuantity("sibur") >= 1 && player.getItemQuantity("mendiane") >= 3)
        return true;
    return false;
}

bool zappy::PlayerCommands::RequirementsIncantationLvl6(const Player &player, const std::unordered_map<int, zappy::Player> &_players)
{
    bool hasEnoughResources = EnoughRessourcesLvl6(player);
    int nbSameLevelPlayers = getNbSameLevelPlayers(player, _players);

    if (nbSameLevelPlayers >= 4 && hasEnoughResources)
        return true;
    return false;
}

// Requirements for incantation level 7

bool zappy::PlayerCommands::EnoughRessourcesLvl7(const Player &player)
{
    if (player.getItemQuantity("linemate") >= 1 && player.getItemQuantity("deraumere") >= 2 && player.getItemQuantity("sibur") >= 3 && player.getItemQuantity("phiras") >= 1)
        return true;
    return false;
}

bool zappy::PlayerCommands::RequirementsIncantationLvl7(const Player &player, const std::unordered_map<int, zappy::Player> &_players)
{
    bool hasEnoughResources = EnoughRessourcesLvl7(player);
    int nbSameLevelPlayers = getNbSameLevelPlayers(player, _players);

    if (nbSameLevelPlayers >= 6 && hasEnoughResources)
        return true;
    return false;
}

// Requirements for incantation level 8

bool zappy::PlayerCommands::EnoughRessourcesLvl8(const Player &player)
{
    if (player.getItemQuantity("linemate") >= 2 && player.getItemQuantity("deraumere") >= 2 && player.getItemQuantity("sibur") >= 2 && player.getItemQuantity("mendiane") >= 2 && player.getItemQuantity("phiras") >= 2)
        return true;
    return false;
}

bool zappy::PlayerCommands::RequirementsIncantationLvl8(const Player &player, const std::unordered_map<int, zappy::Player> &_players)
{
    bool hasEnoughResources = EnoughRessourcesLvl8(player);
    int nbSameLevelPlayers = getNbSameLevelPlayers(player, _players);

    if (nbSameLevelPlayers >= 6 && hasEnoughResources)
        return true;
    return false;
}
