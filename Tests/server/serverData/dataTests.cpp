/*
** EPITECH PROJECT, 2026
** G-YEP-400-PAR-4-1-zappy-19 [WSL: Ubuntu]
** File description:
** dataTests
*/

#include "Server.hpp"
#include "Player.hpp"
#include "Tile.hpp"
#include "Team.hpp"
#include <criterion/criterion.h>

// Tests player class
Test(Player, defaultConstructor)
{
    zappy::Player player;

    cr_assert_eq(player.getLevel(), 1);
    cr_assert_eq(player.getX(), 0);
    cr_assert_eq(player.getY(), 0);
    cr_assert_eq(player.getItemQuantity("food"), 10);
    cr_assert_eq(player.getFd(), -1);
    cr_assert_eq(player.getIsBusy(), false);
    cr_assert_str_eq(player.getTeamName().c_str(), "None");
    cr_assert_eq(player.getItemQuantity("linemate"), 0);
    cr_assert_eq(player.getItemQuantity("thystame"), 0);
}

Test(Player, customConstructor)
{
    zappy::Player player(2, 3, "TeamA", 7);

    cr_assert_eq(player.getX(), 2);
    cr_assert_eq(player.getY(), 3);
    cr_assert_eq(player.getFd(), 7);
    cr_assert_eq(player.getItemQuantity("food"), 10);
    cr_assert_eq(player.getLevel(), 1);
    cr_assert_str_eq(player.getTeamName().c_str(), "TeamA");
}

Test(Player, addResources)
{
    zappy::Player player;

    player.addToInventory("food", 5);
    player.addToInventory("linemate", 2);
    player.addToInventory("linemate", 3);
    player.addToInventory("thystame", 1);
    cr_assert_eq(player.getItemQuantity("food"), 15);
    cr_assert_eq(player.getItemQuantity("linemate"), 5);
    cr_assert_eq(player.getItemQuantity("thystame"), 1);
}

Test(Player, setters)
{
    zappy::Player player;

    player.setLevel(4);
    player.setDirection(SOUTH);
    player.setIsBusy(true);
    cr_assert_eq(player.getLevel(), 4);
    cr_assert_eq(player.getDirection(), SOUTH);
    cr_assert_eq(player.getIsBusy(), true);
}

Test(Player, inventory)
{
    zappy::Player player;
    std::string inventory = player.getInventory();

    cr_assert_str_eq(inventory.c_str(),
        "[food 10, sibur 0, phiras 0, linemate 0, deraumere 0, mendiane 0, thystame 0]\n");
}

Test(Player, currentCommandSetRemove)
{
    zappy::Player player;

    player.setCurrentCommand({"Broadcast", "test"});
    cr_assert_eq(player.getCurrentCommand().size(), 2);
    player.removeCurrentCommand();
    cr_assert_eq(player.getCurrentCommand().size(), 0);
}



// Tests tile class
Test(Tile, defaultAndCustomConstructor)
{
    zappy::Tile defaultTile;
    zappy::Tile tile(3, 4);

    cr_assert_eq(defaultTile.getX(), 0);
    cr_assert_eq(defaultTile.getY(), 0);
    cr_assert_eq(tile.getX(), 3);
    cr_assert_eq(tile.getY(), 4);
}

Test(Tile, ressourceQtDefaultAndUnknown)
{
    zappy::Tile tile;

    cr_assert_eq(tile.getResourceQuantity("food"), 0);
    cr_assert_eq(tile.getResourceQuantity("test"), 0);
}

Test(Tile, setAddRemoveContent)
{
    zappy::Tile tile;

    tile.setContent("linemate", 5);
    cr_assert_eq(tile.getResourceQuantity("linemate"), 5);
    tile.addContent("linemate", 3);
    cr_assert_eq(tile.getResourceQuantity("linemate"), 8);
    tile.removeContent("linemate", 2);
    cr_assert_eq(tile.getResourceQuantity("linemate"), 6);
}

Test(Tile, tileContentString)
{
    zappy::Tile tile;

    tile.setContent("food", 2);
    std::string content = tile.getTileContent();
    cr_assert_str_eq(content.c_str(), "food food");
}



// Tests team class
Test(Team, constructor)
{
    zappy::Team team("TeamA", 6);

    cr_assert_str_eq(team.getName().c_str(), "TeamA");
    cr_assert_eq(team.getMaxPlayers(), 6);
    cr_assert_eq(team.getCurrentPlayers(), 0);
}

Test(Team, addSubCurrentPlayers)
{
    zappy::Team team("TeamA", 6);

    team.addCurrentPlayers(3);
    cr_assert_eq(team.getCurrentPlayers(), 3);
    team.subCurrentPlayers(1);
    cr_assert_eq(team.getCurrentPlayers(), 2);
}

Test(Team, subBelowZeroCurrentPlayers)
{
    zappy::Team team("TeamA", 6);

    team.addCurrentPlayers(2);
    team.subCurrentPlayers(5);
    cr_assert_eq(team.getCurrentPlayers(), 0);
}

Test(Team, subBelowZeroMaxPlayers)
{
    zappy::Team team("TeamA", 2);

    team.subMaxPlayers(5);
    cr_assert_eq(team.getMaxPlayers(), 0);
}



// Tests parseCommand
Test(ParseCommand, singleWord)
{
    Server server;
    std::vector<std::string> cmd = server.parseCommand("Forward");

    cr_assert_eq(cmd.size(), 1);
    cr_assert_str_eq(cmd[0].c_str(), "Forward");
}

Test(ParseCommand, multipleWords)
{
    Server server;
    std::vector<std::string> cmd = server.parseCommand("Broadcast test test2");

    cr_assert_eq(cmd.size(), 3);
    cr_assert_str_eq(cmd[0].c_str(), "Broadcast");
    cr_assert_str_eq(cmd[1].c_str(), "test");
    cr_assert_str_eq(cmd[2].c_str(), "test2");
}

Test(ParseCommand, whitespaceHandling)
{
    Server server;
    std::vector<std::string> cmd = server.parseCommand(" Take    food    ");

    cr_assert_eq(cmd.size(), 2);
    cr_assert_str_eq(cmd[0].c_str(), "Take");
    cr_assert_str_eq(cmd[1].c_str(), "food");
}

Test(ParseCommand, emptyInput)
{
    Server server;
    std::vector<std::string> cmd = server.parseCommand("");
    cr_assert_eq(cmd.size(), 0);
}
