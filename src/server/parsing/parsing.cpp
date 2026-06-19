/*
** EPITECH PROJECT, 2026
** G-YEP-400-PAR-4-1-zappy-19
** File description:
** parsing
*/

#include "Server.hpp"
#include "Utils.hpp"
#include <getopt.h>
#include <iostream>

// Parsing des arguments pour le binaire du server. Return un objet "vide" de la classe Server en cas d'erreur.
Server Server::parsingServer(const int ac, char *const *av)
{
    int opt;
    Server server;
    Utils utils;

    server.setFreq(100); // Freq par defaut a 100 donc on initialise ici.
    while ((opt = getopt(ac, av, "p:x:y:n:c:f:")) != -1) {
        switch (opt) {
            case 'p':
                server.setPort(std::atoi(optarg));
                break;
            case 'x':
                server.setWidth(std::atoi(optarg));
                break;
            case 'y':
                server.setHeight(std::atoi(optarg));
                break;
            case 'c':
                server.setClientsNb(std::atoi(optarg));
                break;
            case 'f':
                server.setFreq(std::atoi(optarg));
                break;
            case 'n': {
                server.setTeamNames(optarg);
                while (optind < ac && av[optind][0] != '-') {
                    server.setTeamNames(av[optind]);
                    optind++;
                }
                break;
            }
            default:
                utils.helpServer();
                return Server();
        }
    }
    if (server.getPort() <= 0 || server.getWidth() <= 0 || server.getHeight() <= 0 || server.getTeamNames().empty() || server.getClientsNb() <= 0 || server.getFreq() <= 0) {
        std::cerr << "Error: invalids or missing arguments" << std::endl;
        utils.helpServer();
        return Server();
    }
    return Server(server.getPort(), server.getWidth(), server.getHeight(),
        server.getTeamNames(), server.getClientsNb(), server.getFreq());
}
