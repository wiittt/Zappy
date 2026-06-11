/*
** EPITECH PROJECT, 2026
** main
** File description:
** the main
*/

#include "Utils.hpp"
#include "Server.hpp"
#include <string>
#include <iostream>

int main(const int ac, char *const *av)
{
    Utils utils;

    if (ac == 2 && std::string(av[1]) == "--help")
        return utils.helpServer();
    Server server = Server::parsingServer(ac, av);
    if (server.getPort() == 0)
        return 84;
    std::cout << "Server is running on port " << server.getPort() << " with a map of " << server.getWidth() << "x" << server.getHeight() << " and " << server.getTeamNames().size() << " teams." << std::endl;
    return 0;
}
