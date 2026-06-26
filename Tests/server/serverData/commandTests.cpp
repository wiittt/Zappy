/*
** EPITECH PROJECT, 2026
** G-YEP-400-PAR-4-1-zappy-19 [WSL: Ubuntu]
** File description:
** commandTests
*/

#include "Player.hpp"
#include "PlayerCommands.hpp"
#include "Tile.hpp"
#include "Team.hpp"
#include "Client.hpp"
#include <criterion/criterion.h>
#include <algorithm>
#include <map>
#include <unordered_map>
#include <utility>
#include <string>



// Forward command tests
Test(Forward, forwardEast)
{
    zappy::PlayerCommands cmds;
    zappy::Player player(5, 5, "Team", 1);
    std::map<std::pair<size_t, size_t>, zappy::Tile> tiles;

    player.setDirection(EAST);
    std::string res = cmds.forward(player, 10, 10, tiles);

    cr_assert_str_eq(res.c_str(), "ok\n");
    cr_assert_eq(player.getX(), 6);
    cr_assert_eq(player.getY(), 5);
}

Test(Forward, forwardSouth)
{
    zappy::PlayerCommands cmds;
    zappy::Player player(5, 5, "Team", 1);
    std::map<std::pair<size_t, size_t>, zappy::Tile> tiles;

    player.setDirection(SOUTH);
    cmds.forward(player, 10, 10, tiles);

    cr_assert_eq(player.getX(), 5);
    cr_assert_eq(player.getY(), 6);
}

Test(Forward, forwardWest)
{
    zappy::PlayerCommands cmds;
    zappy::Player player(5, 5, "Team", 1);
    std::map<std::pair<size_t, size_t>, zappy::Tile> tiles;

    player.setDirection(WEST);
    cmds.forward(player, 10, 10, tiles);

    cr_assert_eq(player.getX(), 4);
    cr_assert_eq(player.getY(), 5);
}

Test(Forward, forwardNorth)
{
    zappy::PlayerCommands cmds;
    zappy::Player player(5, 5, "Team", 1);
    std::map<std::pair<size_t, size_t>, zappy::Tile> tiles;

    player.setDirection(NORTH);
    cmds.forward(player, 10, 10, tiles);

    cr_assert_eq(player.getX(), 5);
    cr_assert_eq(player.getY(), 4);
}

Test(Forward, northBottom)
{
    zappy::PlayerCommands cmds;
    zappy::Player player(0, 0, "Team", 1);
    std::map<std::pair<size_t, size_t>, zappy::Tile> tiles;

    player.setDirection(NORTH);
    cmds.forward(player, 10, 10, tiles);

    cr_assert_eq(player.getY(), 9);
}

Test(Forward, westEast)
{
    zappy::PlayerCommands cmds;
    zappy::Player player(0, 0, "Team", 1);
    std::map<std::pair<size_t, size_t>, zappy::Tile> tiles;

    player.setDirection(WEST);
    cmds.forward(player, 10, 10, tiles);

    cr_assert_eq(player.getX(), 9);
}

Test(Forward, eastWest)
{
    zappy::PlayerCommands cmds;
    zappy::Player player(9, 0, "Team", 1);
    std::map<std::pair<size_t, size_t>, zappy::Tile> tiles;

    player.setDirection(EAST);
    cmds.forward(player, 10, 10, tiles);

    cr_assert_eq(player.getX(), 0);
}



// Rotation command tests
Test(Right, rotateRight)
{
    zappy::PlayerCommands cmds;
    zappy::Player player;

    player.setDirection(NORTH);
    cmds.right(player);
    cr_assert_eq(player.getDirection(), EAST);
}

Test(Left, rotateLeft)
{
    zappy::PlayerCommands cmds;
    zappy::Player player;

    player.setDirection(NORTH);
    cmds.left(player);
    cr_assert_eq(player.getDirection(), WEST);
}



// Look command tests
Test(Look, ownTileIsFirstAndFormat)
{
    zappy::PlayerCommands cmds;
    zappy::Player player(5, 5, "Team", 1);
    std::map<std::pair<size_t, size_t>, zappy::Tile> tiles;
    tiles[{5, 5}].setContent("food", 1);
    std::string res = cmds.look(player, 10, 10, tiles);

    cr_assert_str_eq(res.c_str(), "[food,,,]\n");
}



// Inventory command tests
Test(Inventory, newPlayerInv)
{
    zappy::PlayerCommands cmds;
    zappy::Player player;
    std::string res = cmds.inventory(player);

    cr_assert_str_eq(res.c_str(), "[food 10, sibur 0, phiras 0, linemate 0, deraumere 0, mendiane 0, thystame 0]\n");
}

Test(Inventory, invAfterPickUp)
{
    zappy::PlayerCommands cmds;
    zappy::Player player;

    player.addToInventory("linemate", 3);
    std::string res = cmds.inventory(player);
    cr_assert_str_eq(res.c_str(), "[food 10, sibur 0, phiras 0, linemate 3, deraumere 0, mendiane 0, thystame 0]\n");
}



// Fork command tests
Test(Fork, addEggToTeam)
{
    zappy::PlayerCommands cmds;
    zappy::Player player(2, 3, "Team", 1);
    std::unordered_map<std::string, zappy::Team> teams;

    teams["Team"] = zappy::Team("Team", 5);
    std::string res = cmds.fork(player, teams);
    cr_assert_str_eq(res.c_str(), "ok\n");
    cr_assert_eq(teams["Team"].getMaxPlayers(), 6);
    cr_assert_eq(teams["Team"].getEggs().size(), 1);
}



// Trajectory tests
Test(GetTrajectory, sameTileTrajectory)
{
    zappy::PlayerCommands cmds;
    zappy::Player target(3, 3, "Team", 1);

    cr_assert_eq(cmds.getTrajectory(target, 3, 3, 10, 10), 0);
}

Test(GetTrajectory, broadcasterInFront)
{
    zappy::PlayerCommands cmds;
    zappy::Player target(0, 1, "Team", 1);

    target.setDirection(NORTH);
    cr_assert_eq(cmds.getTrajectory(target, 0, 0, 10, 10), 1);
}

// Incantation requirements tests
Test(RequirementsForIncantation, lvl2Success)
{
    zappy::PlayerCommands cmds;
    zappy::Player player(0, 0, "Team", 1);
    zappy::Tile tile;
    std::unordered_map<int, zappy::Player> players;

    players[1] = player;
    tile.setContent("linemate", 1);
    cr_assert_eq(cmds.RequirementsForIncantation(2, player, players, tile), true);
}

Test(RequirementsForIncantation, lvl2MissingLinemate)
{
    zappy::PlayerCommands cmds;
    zappy::Player player(0, 0, "Team", 1);
    zappy::Tile tile;
    std::unordered_map<int, zappy::Player> players;

    players[1] = player;
    cr_assert_eq(cmds.RequirementsForIncantation(2, player, players, tile), false);
}