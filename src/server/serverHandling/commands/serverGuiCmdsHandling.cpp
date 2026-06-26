/*
** EPITECH PROJECT, 2026
** G-YEP-400-PAR-4-1-zappy-19 [WSL: Ubuntu]
** File description:
** serverGuiCmdsHandling
*/

#include "Server.hpp"
#include "Utils.hpp"

void Server::registerGuiCommands()
{
    _graphicCommands["msz"] = [this](int fd, const std::vector<std::string> &args) {
        (void)args;
        std::string response = _graphicCommandsHandler.msz(_width, _height);
        _clients[fd].getSocket().write(response);
    };
    _graphicCommands["bct"] = [this](int fd, const std::vector<std::string> &args) {
        std::string response = _graphicCommandsHandler.bct(_tiles[{std::stoi(args[1]), std::stoi(args[2])}]);
        _clients[fd].getSocket().write(response);
    };
    _graphicCommands["mct"] = [this](int fd, const std::vector<std::string> &args) {
        (void)args;
        std::string response = _graphicCommandsHandler.mct(_tiles);
        _clients[fd].getSocket().write(response);
    };
    _graphicCommands["sgt"] = [this](int fd, const std::vector<std::string> &args) {
        (void)args;
        std::string response = _graphicCommandsHandler.sgt(_freq);
        _clients[fd].getSocket().write(response);
    };
    _graphicCommands["tna"] = [this](int fd, const std::vector<std::string> &args) {
        (void)args;
        std::string response = _graphicCommandsHandler.tna(_teamNames);
        _clients[fd].getSocket().write(response);
    };
    _graphicCommands["ppo"] = [this](int fd, const std::vector<std::string> &args) {
        (void)args;
        int pFd = checkPlayerId(args, fd);
        if (pFd == -84)
            return;

        std::string response = _graphicCommandsHandler.ppo(_players[pFd]);
        _clients[fd].getSocket().write(response);
    };
    _graphicCommands["plv"] = [this](int fd, const std::vector<std::string> &args) {
        (void)args;
        int pFd = checkPlayerId(args, fd);
        if (pFd == -84)
            return;

        std::string response = _graphicCommandsHandler.plv(_players[pFd]);
        _clients[fd].getSocket().write(response);
    };
    _graphicCommands["pin"] = [this](int fd, const std::vector<std::string> &args) {
        (void)args;
        int pFd = checkPlayerId(args, fd);
        if (pFd == -84)
            return;

        std::string response = _graphicCommandsHandler.pin(_players[pFd]);
        _clients[fd].getSocket().write(response);
    };
    _graphicCommands["sst"] = [this](int fd, const std::vector<std::string> &args) {
        (void)args;
        if (args.size() != 2 || args[1].empty() || std::stoi(args[1]) <= 0) {
            _clients[fd].getSocket().write("sbp\n");
            return;
        }
        _freq = std::stoi(args[1]);
        _clients[fd].getSocket().write("sst " + std::to_string(_freq) + "\n");
    };

}