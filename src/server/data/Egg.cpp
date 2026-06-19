/*
** EPITECH PROJECT, 2026
** G-YEP-400-PAR-4-1-zappy-19 [WSL: Ubuntu]
** File description:
** Egg
*/

#include "Egg.hpp"

zappy::Egg::Egg()
{
    uuid_t uuid;
    uuid_generate(uuid);
    char char_uuid[37];
    uuid_unparse(uuid, char_uuid);
    _uuid = std::string(char_uuid);
};

zappy::Egg::Egg(const std::string &teamName, size_t x, size_t y): _teamName(teamName), _x(x), _y(y)
{
    uuid_t uuid;
    uuid_generate(uuid);
    char char_uuid[37];
    uuid_unparse(uuid, char_uuid);
    _uuid = std::string(char_uuid);
};