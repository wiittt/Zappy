/*
** EPITECH PROJECT, 2026
** G-YEP-400-PAR-4-1-zappy-19 [WSL: Ubuntu]
** File description:
** Client
*/

#include "Client.hpp"

void server::Client::addToBuffer(std::vector<std::string> &cmdVec)
{
    if (_cmdBuffer.size() >= 10)
        return;
    _cmdBuffer.push_back(cmdVec);
}