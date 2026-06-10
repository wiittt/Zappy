/*
** EPITECH PROJECT, 2026
** G-YEP-400-PAR-4-1-zappy-19
** File description:
** help
*/

#include "Utils.hpp"
#include <iostream>

int Utils::helpServer(void)
{
    std::cout << "USAGE: ./zappy_server -p port -x width -y height -n name1 name2 ... -c clientsNb -f freq" << std::endl;
    return 0;
}

int Utils::helpAi(void)
{
    std::cout << "USAGE: ./zappy_ai -p port -n name -h machine" << std::endl;
    return 0;
}

int Utils::helpGui(void)
{
    std::cout << "USAGE: ./zappy_gui -p port -h machine" << std::endl;
    return 0;
}
