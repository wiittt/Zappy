/*
** EPITECH PROJECT, 2026
** G-YEP-400-PAR-4-1-zappy-19 [WSL: Ubuntu]
** File description:
** serverCommands
*/

#include "Server.hpp"
#include <sstream>

void Server::dispatchCommand(int fd, const std::string &inputUser)
{
    std::vector<std::string> cmdVec = parseCommand(inputUser);
    
    if (_clients[fd].getClientTeam() == "None") {
        setPlayerTeamAndInit(cmdVec[0], fd);
        return;
    } else if (_clients[fd].getClientTeam() == "GRAPHIC") {
        auto it = _graphicCommands.find(cmdVec[0]);
        if (it != _graphicCommands.end()) {
            _clients[fd].addToBuffer(cmdVec);
            return;
        }
        _clients[fd].getSocket().write("suc\n");
    } else {
        auto it = _playerCommands.find(cmdVec[0]);
        if (it != _playerCommands.end()) {
            _clients[fd].addToBuffer(cmdVec);
            return;
        }
        _clients[fd].getSocket().write("ko : unknown command \"" + cmdVec[0]
        + "\"\r\n");
    }
}

void Server::registerGuiCommands()
{
    _graphicCommands["Help"] = [this](int fd,
        const std::vector<std::string>& args) {
        (void)args;
        help(fd);
    };
    _graphicCommands["Exit"] = [this](int fd,
        const std::vector<std::string>& args) {
        (void)args;
        removeClient(fd);
    };
}

void Server::registerPlayerCommands()
{
    _playerCommands["Help"] = [this](int fd,
        const std::vector<std::string>& args) {
        (void)args;
        help(fd);
    };
    _playerCommands["Exit"] = [this](int fd,
        const std::vector<std::string>& args) {
        (void)args;
        removeClient(fd);
    };
}

std::vector<std::string> Server::parseCommand(const std::string &inputUser)
{
    std::stringstream ss(inputUser);
    std::string word;
    std::vector<std::string> cmdVec;

    while (ss >> word)
        cmdVec.push_back(word);
    return cmdVec;
}

void Server::processRequests()
{
    std::vector<std::string> cmdVec;

    for (auto it = _clients.begin(); it != _clients.end(); it++) {
        if (it->second.getCmdBuffer().empty())
            continue;
        cmdVec = it->second.getCmdBuffer().front();
        it->second.getCmdBuffer().pop_front();
        if (it->second.getClientTeam() == "GRAPHIC") {
            auto cmd = _graphicCommands.find(cmdVec[0]);
            (void)cmd;
            // exec gui command
        } else {
            auto cmd = _playerCommands.find(cmdVec[0]);
            (void)cmd;
            // exec player command
        }
    }
}