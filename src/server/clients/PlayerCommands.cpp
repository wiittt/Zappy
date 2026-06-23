/*
** EPITECH PROJECT, 2026
** G-YEP-400-PAR-4-1-zappy-19 [WSL: Ubuntu]
** File description:
** ClientCommands
*/

#include "Player.hpp"
#include "PlayerCommands.hpp"
#include "Server.hpp"
#include "Utils.hpp"
#include <cmath>
#include <algorithm>
#include <unistd.h>

#define LEFT -1
#define DOWN -1
#define UP 1
#define RIGHT 1
#define SAME 0

zappy::PlayerCommands::PlayerCommands()
{
    _Kdirection[{0, 0}] = 0;
    _Kdirection[{0, 1}] = 1;
    _Kdirection[{-1, 1}] = 2;
    _Kdirection[{-1, 0}] = 3;
    _Kdirection[{-1, -1}] = 4;
    _Kdirection[{0, -1}] = 5;
    _Kdirection[{1, -1}] = 6;
    _Kdirection[{1, 0}] = 7;
    _Kdirection[{1, 1}] = 8;
}

// Avancer d'une case (Temps: 7/f, Réponse: ok)
std::string zappy::PlayerCommands::forward(Player &player, size_t mapWidth,
    size_t mapHeight, std::map<std::pair<size_t, size_t>, Tile> &tiles)
{
    size_t x = player.getX();
    size_t y = player.getY();

    tiles[{x, y}].removeContent("player", 1);
    switch (player.getDirection()) {
        case Direction::NORTH:
            y = (y == 0) ? (mapHeight - 1) : (y - 1);
            break;
        case Direction::EAST:
            x = (x + 1) % mapWidth;
            break;
        case Direction::SOUTH:
            y = (y + 1) % mapHeight;
            break;
        case Direction::WEST:
            x = (x == 0) ? (mapWidth - 1) : (x - 1);
            break;
    }
    player.setX(x);
    player.setY(y);
    tiles[{x, y}].addContent("player", 1);
    return "ok\n";
}

// Tourner à droite de 90° (Temps: 7/f, Réponse: ok)
std::string zappy::PlayerCommands::right(Player &player)
{
    switch (player.getDirection()) {
        case Direction::NORTH:
            player.setDirection(Direction::EAST);
            break;
        case Direction::EAST:
            player.setDirection(Direction::SOUTH);
            break;
        case Direction::SOUTH:
            player.setDirection(Direction::WEST);
            break;
        case Direction::WEST:
            player.setDirection(Direction::NORTH);
            break;
    }
    return "ok\n";
}

// Tourner à gauche de 90° (Temps: 7/f, Réponse: ok)
std::string zappy::PlayerCommands::left(Player &player)
{
    switch (player.getDirection()) {
        case Direction::NORTH:
            player.setDirection(Direction::WEST);
            break;
        case Direction::WEST:
            player.setDirection(Direction::SOUTH);
            break;
        case Direction::SOUTH:
            player.setDirection(Direction::EAST);
            break;
        case Direction::EAST:
            player.setDirection(Direction::NORTH);
            break;
    }
    return "ok\n";
}

// Calcule une coordonnée de case sur la map (gère les valeurs négatives et le débordement)
static size_t calcTileCoord(int coord, int mapSize)
{
    return static_cast<size_t>(((coord % mapSize) + mapSize) % mapSize);
}

// Retourne le vecteur avant (fwdX, fwdY) et latéral gauche->droite (latX, latY)
std::pair<std::pair<int, int>, std::pair<int, int>> zappy::PlayerCommands::getViewVectors(Direction direction) const
{
    switch (direction) {
        case Direction::NORTH:
            return {{0, -1}, {1, 0}};
        case Direction::EAST:
            return {{1, 0}, {0, 1}};
        case Direction::SOUTH:
            return {{0, 1}, {-1, 0}};
        case Direction::WEST:
            return {{-1, 0}, {0, -1}};
    }
    return {{0, -1}, {1, 0}};
}

// Champ de vision (Temps: 7/f, Réponse: [tile0,tile1,...])
std::string zappy::PlayerCommands::look(const Player &player, size_t mapWidth, size_t mapHeight,
    std::map<std::pair<size_t, size_t>, Tile> &tiles)
{
    std::string result = "[";
    int level = static_cast<int>(player.getLevel());
    int playerX = static_cast<int>(player.getX());
    int playerY = static_cast<int>(player.getY());
    auto [forward, lateral] = getViewVectors(player.getDirection());
    bool firstTile = true;

    // Pour chaque rangée de 0 (case du joueur) jusqu'à son niveau actuel
    for (int row = 0; row <= level; row++) {
        // Chaque rangée contient (2 * row + 1) cases, de -row à +row
        for (int offset = -row; offset <= row; offset++) {
            // Séparateur entre les tiles
            if (!firstTile)
                result += ",";
            firstTile = false;
            // Calcul de la position de la tile sur la map
            size_t tileX = calcTileCoord(playerX + forward.first * row + lateral.first * offset, static_cast<int>(mapWidth));
            size_t tileY = calcTileCoord(playerY + forward.second * row + lateral.second * offset, static_cast<int>(mapHeight));
            // Ajout du contenu de la tile
            if (tiles.find({tileX, tileY}) != tiles.end()) {
                std::string content = tiles[{tileX, tileY}].getTileContent();
                if (!content.empty())
                    result += content;
            }
        }
    }
    result += "]\n";
    std::cout << RED_TXT << "[DEBUG]" << RESET_TXT << " Player: " << player.getFd() << ", Commands: look, Result: " << result;
    return result;
}

// Voir l'inventaire et le temps restant à vivre (Temps: 1/f, Réponse: [linemate n, sibur n,...])
std::string zappy::PlayerCommands::inventory(const Player player)
{
    return player.getInventory();
}

size_t zappy::PlayerCommands::getTrajectory(const zappy::Player &target,
    size_t broadCasterX, size_t broadCasterY, size_t mapWidth, size_t mapHeight)
{
    size_t targetX = target.getX();
    size_t targetY = target.getY();
    int directionX = 0;
    int directionY = 0;
    int K = 0;

    if (targetX == broadCasterX && targetY == broadCasterY)
        return 0;
    // get direction from broadcaster to target on X axis
    if (targetX == broadCasterX) {
        directionX = SAME;
    } else {
        int tXRight = broadCasterX + (mapWidth - targetX);
        int tXLeft = targetX + (mapWidth - broadCasterX);
        int tXRelative = (targetX > broadCasterX) ? targetX - broadCasterX : broadCasterX - targetX;
        if (std::min(tXLeft, tXRight) >= tXRelative)
            directionX = (targetX > broadCasterX) ? LEFT : RIGHT;
        else
            directionX = (tXLeft < tXRight) ? LEFT : RIGHT;
    }
    // get direction from broadcaster to target on Y axis
    if (targetY == broadCasterY) {
        directionY = SAME;
    } else {
        int tYDown = broadCasterY + (mapHeight - targetY);
        int tYUp = targetY + (mapHeight - broadCasterY);
        int tYRelative = (targetY > broadCasterY) ? targetY - broadCasterY : broadCasterY - targetY;
        if (std::min(tYUp, tYDown) >= tYRelative)
            directionY = (targetY > broadCasterY) ? UP : DOWN;
        else
            directionY = (tYUp < tYDown) ? UP : DOWN;
    }
    // get K value from directionX and directionY
    K = _Kdirection[{directionX, directionY}];
    // offeset K value depending on target rotation
    int offset = 0;
    (target.getDirection() == EAST) ? offset = 2 : offset;
    (target.getDirection() == SOUTH) ? offset = 4 : offset;
    (target.getDirection() == WEST) ? offset = 6 : offset;
    return ((K - 1 + offset) % 8) + 1;
}

// Émettre un message texte à tous les joueurs (Temps: 7/f, Réponse: ok)
std::string zappy::PlayerCommands::broadcast(const Player player, const std::string &text,
    std::unordered_map<int, server::Client> &_clients,
    std::unordered_map<int, zappy::Player> &_players, size_t mapWidth, size_t mapHeight)
{
    size_t broadCasterX = player.getX();
    size_t broadCasterY = player.getY();

    for (auto &clientObj : _clients) {
        int clientFd = clientObj.second.getFd();
        if (clientFd == player.getFd())
            continue;
        if (_players.find(clientFd) != _players.end()) {
            zappy::Player &targetPlayer = _players[clientFd];
            size_t k = getTrajectory(targetPlayer, broadCasterX, broadCasterY, mapWidth, mapHeight);
            std::string message = "message " + std::to_string(k) + ", " + text + "\n";
            clientObj.second.getSocket().write(message);
        } else if (clientObj.second.getClientTeam() == "GRAPHIC") {
            std::string message = "pbc #" + std::to_string(player.getFd()) + " " + text + "\n";
            clientObj.second.getSocket().write(message);
        }
    }
    return "ok\n";
}

// Pondre un œuf / créer un slot de connexion (Temps: 42/f, Réponse: ok)
std::string zappy::PlayerCommands::fork(const Player &player,
    std::vector<zappy::Egg> &eggs,
    std::unordered_map<std::string, zappy::Team> &teams)
{
    std::string teamName = player.getTeamName();

    eggs.emplace_back(teamName, player.getX(), player.getY());
    teams[teamName].addMaxPlayers(1);
    return "ok\n";
}

// Expulser les joueurs de la case actuelle dans la direction du regard (Temps: 7/f, Réponse: ok / ko)
std::string zappy::PlayerCommands::eject(const Player &player,
    std::map<std::pair<size_t, size_t>, zappy::Tile> &tiles,
    std::unordered_map<int, server::Client> &_clients,
    std::unordered_map<int, zappy::Player> &_players, size_t mapWidth, size_t mapHeight)
{
    size_t x = player.getX();
    size_t y = player.getY();
    int DirX = 0;
    int DirY = 0;

    // Setting direction in which to push other players
    (player.getDirection() == Direction::NORTH) ? DirY++ : DirY;
    (player.getDirection() == Direction::EAST) ? DirX++ : DirX;
    (player.getDirection() == Direction::SOUTH) ? DirY-- : DirY;
    (player.getDirection() == Direction::WEST) ? DirX-- : DirX;
    // looping through players and updating their position as well as sending them eject msg
    for (auto &PlayerObj : _players) {
        if (PlayerObj.first == player.getFd() || PlayerObj.second.getX() != x || PlayerObj.second.getY() != y)
            continue;
        // Removing player from ancient tile and adding to new one
        tiles[{x, y}].removeContent("player", 1);
        PlayerObj.second.setX((x + DirX + mapWidth) % mapWidth);
        PlayerObj.second.setY((y + DirY + mapHeight) % mapHeight);
        tiles[{PlayerObj.second.getX(), PlayerObj.second.getY()}].addContent("player", 1);
        _clients[PlayerObj.first].getSocket().write("eject: "
            + std::to_string(getTrajectory(PlayerObj.second, x, y, mapWidth, mapHeight))
            + "\n");
        // Sending eject msg to all graphic clients
        for (auto &it : _clients)
            if (it.second.getClientTeam() == "GRAPHIC")
                it.second.getSocket().write("pex #" + std::to_string(player.getFd()) + "\n");
    }
    return "ok\n";
}

// Ramasser une ressource au sol (Temps: 7/f, Réponse: ok / ko)
std::string zappy::PlayerCommands::takeObject(Player &player, const std::string &object, zappy::Tile &tile)
{
    std::cout << RED_TXT << "[DEBUG]" << RESET_TXT << " Player: " << player.getFd() << ", Commands: take, Object: " << GREEN_TXT << object << RESET_TXT << std::endl;
    sleep(1);
    if (tile.getResourceQuantity(object) <= 0)
        return "ko\n";
    (object == "food") ? player.addFood(1) : player.addFood(0);
    (object == "linemate") ? player.addLinemate(1) : player.addLinemate(0);
    (object == "deraumere") ? player.addDeraumere(1) : player.addDeraumere(0);
    (object == "sibur") ? player.addSibur(1) : player.addSibur(0);
    (object == "mendiane") ? player.addMendiane(1) : player.addMendiane(0);
    (object == "phiras") ? player.addPhiras(1) : player.addPhiras(0);
    (object == "thystame") ? player.addThystame(1) : player.addThystame(0);
    tile.removeContent(object, 1);
    std::cout << RED_TXT << "[DEBUG]" << RESET_TXT << " Player: " << player.getFd() << ", Commands: take, Object: " << GREEN_TXT << object << RESET_TXT << std::endl;
    return "ok\n";
}

// Poser une ressource au sol (Temps: 7/f, Réponse: ok / ko)
std::string zappy::PlayerCommands::setObject(Player &player, const std::string &object, zappy::Tile &tile)
{
    if ((object == "food" && player.getFood() < 1)
        || (object == "linemate" && player.getLinemate() <= 0)
        || (object == "deraumere" && player.getDeraumere() <= 0)
        || (object == "sibur" && player.getSibur() <= 0)
        || (object == "mendiane" && player.getMendiane() <= 0)
        || (object == "phiras" && player.getPhiras() <= 0)
        || (object == "thystame" && player.getThystame() <= 0))
        return "ko\n";
    (object == "food") ? player.addFood(-1) : player.addFood(0);
    (object == "linemate") ? player.addLinemate(-1) : player.addLinemate(0);
    (object == "deraumere") ? player.addDeraumere(-1) : player.addDeraumere(0);
    (object == "sibur") ? player.addSibur(-1) : player.addSibur(0);
    (object == "mendiane") ? player.addMendiane(-1) : player.addMendiane(0);
    (object == "phiras") ? player.addPhiras(-1) : player.addPhiras(0);
    (object == "thystame") ? player.addThystame(-1) : player.addThystame(0);
    tile.addContent(object, 1);
    return "ok\n";
}

// Lancer le rituel d'élévation de niveau (Temps: 300/f, Réponse: "Elevation underway" puis "Current level: k" / ko)
std::string zappy::PlayerCommands::incantation(const Player &player, std::unordered_map<int, zappy::Player> &_players)
{
    switch (player.getLevel()) {
        case 1:
            if (RequirementsIncantationLvl2(player, _players) == false)
                return "ko\n";
            break;
        case 2:
            if (RequirementsIncantationLvl3(player, _players) == false)
                return "ko\n";
            break;
        case 3:
            if (RequirementsIncantationLvl4(player, _players) == false)
                return "ko\n";
            break;
        case 4:
            if (RequirementsIncantationLvl5(player, _players) == false)
                return "ko\n";
            break;
        case 5:
            if (RequirementsIncantationLvl6(player, _players) == false)
                return "ko\n";
            break;
        case 6:
            if (RequirementsIncantationLvl7(player, _players) == false)
                return "ko\n";
            break;
        case 7: 
            if (RequirementsIncantationLvl8(player, _players) == false)
                return "ko\n";
            break;
        default:
            return "ko\n";
    }
    return "Elevation underway\n";
}
