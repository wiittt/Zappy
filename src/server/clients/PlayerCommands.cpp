/*
** EPITECH PROJECT, 2026
** G-YEP-400-PAR-4-1-zappy-19 [WSL: Ubuntu]
** File description:
** ClientCommands
*/

#include "Player.hpp"
#include "PlayerCommands.hpp"

// Avancer d'une case (Temps: 7/f, Réponse: ok)
void zappy::PlayerCommands::forward(const Player player)
{
    return;
}

// Tourner à droite de 90° (Temps: 7/f, Réponse: ok)
void zappy::PlayerCommands::right(const Player player)
{
    return;
}

// Tourner à gauche de 90° (Temps: 7/f, Réponse: ok)
void zappy::PlayerCommands::left(const Player player)
{
    return;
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
