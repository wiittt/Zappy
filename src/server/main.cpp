/*
** EPITECH PROJECT, 2026
** main
** File description:
** the main
*/

#include "Utils.hpp"
#include <string>

int main(const int ac, const char **av)
{
    Utils utils;

    if (ac == 2 && std::string(av[1]) == "--help")
        return utils.helpServer();
    return 0;
}
