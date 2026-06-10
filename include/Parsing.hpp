/*
** EPITECH PROJECT, 2026
** G-YEP-400-PAR-4-1-zappy-19
** File description:
** Parsing
*/

#ifndef PARSING_HPP_
#define PARSING_HPP_

#include "Utils.hpp"
#include "Server.hpp"

class Parsing {
    public:
        Parsing() = default;
        ~Parsing() = default;

        Server parsingServer(const int ac, char *const *av);
};

#endif /* !PARSING_HPP_ */
