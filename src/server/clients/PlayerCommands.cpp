/*
** EPITECH PROJECT, 2026
** G-YEP-400-PAR-4-1-zappy-19 [WSL: Ubuntu]
** File description:
** ClientCommands
*/

#include "Player.hpp"
#include "PlayerCommands.hpp"
#include "Server.hpp"

// Avancer d'une case (Temps: 7/f, Réponse: ok)
std::string zappy::PlayerCommands::forward(Player &player, size_t mapWidth, size_t mapHeight)
{
    size_t x = player.getX();
    size_t y = player.getY();

    switch (player.getDirection()) {
        case Direction::NORTH:
            y = (y == 0) ? (mapHeight - 1) : (y - 1);
            break;
        case Direction::EAST:
            x = (x + 1) % mapWidth;
            break;
        case Direction::SOUTH:
            x = (x - 1 + mapWidth) % mapWidth;
            break;
        case Direction::WEST:
            x = (x == 0) ? (mapWidth - 1) : (x - 1);
            break;
    }
    player.setX(x);
    player.setY(y);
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

// Champ de vision (Temps: 7/f, Réponse: [tile1, tile2,...])
void zappy::PlayerCommands::look(const Player player)
{
    return;
}

// Voir l'inventaire et le temps restant à vivre (Temps: 1/f, Réponse: [linemate n, sibur n,...])
std::string zappy::PlayerCommands::inventory(const Player player)
{
    return player.getInventory();
}

// Émettre un message texte à tous les joueurs (Temps: 7/f, Réponse: ok)
void zappy::PlayerCommands::broadcast(const Player player, const std::string &text)
{
    return;
}

// Demander le nombre de slots d'équipe inutilisés (Temps: Instantané, Réponse: valeur)
void zappy::PlayerCommands::connectNbr(const Player player)
{
    return;
}

// Pondre un œuf / créer un slot de connexion (Temps: 42/f, Réponse: ok)
void zappy::PlayerCommands::fork(const Player player)
{
    return;
}

// Expulser les joueurs de la case actuelle dans la direction du regard (Temps: 7/f, Réponse: ok / ko)
void zappy::PlayerCommands::eject(const Player player)
{
    return;
}

// Ramasser une ressource au sol (Temps: 7/f, Réponse: ok / ko)
void zappy::PlayerCommands::takeObject(const Player player, const std::string &object)
{
    return;
}

// Poser une ressource au sol (Temps: 7/f, Réponse: ok / ko)
void zappy::PlayerCommands::setObject(const Player player, const std::string &object)
{
    return;
}

// Lancer le rituel d'élévation de niveau (Temps: 300/f, Réponse: "Elevation underway" puis "Current level: k" / ko)
void zappy::PlayerCommands::incantation(const Player player)
{
    return;
}
