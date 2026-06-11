/*
** EPITECH PROJECT, 2026
** main
** File description:
** the main
*/

#include "Utils.hpp"
#include "Parsing.hpp"
#include <string>

int main(const int ac, char *const *av)
{
    Utils utils;
    Parsing parsing;

    if (ac == 2 && std::string(av[1]) == "--help")
        return utils.helpServer();
    Server server = parsing.parsingServer(ac, av);
    if (server.getPort() == 0)
        return 84;
    return server.startServer();
}
