/*
** EPITECH PROJECT, 2026
** G-YEP-400-PAR-4-1-zappy-19 [WSL: Ubuntu]
** File description:
** serverCommands
*/

#include "Server.hpp"
#include "Utils.hpp"
#include <sstream>

void Server::dispatchCommand(int fd, const std::string &inputUser)
{
    std::vector<std::string> cmdVec = parseCommand(inputUser);
    
    if (cmdVec.empty())
        return;
    if (_clients[fd].getClientTeam() == "None") {
        setPlayerTeamAndInit(cmdVec[0], fd);
        return;
    } else if (_clients[fd].getClientTeam() == "GRAPHIC" && _clients[fd].getCmdBuffer().size() < 10) {
        auto it = _graphicCommands.find(cmdVec[0]);
        if (it != _graphicCommands.end()) {
            _clients[fd].addToBuffer(cmdVec);
            std::cout << RED_TXT << "[DEBUG]" << RESET_TXT << " Command received from GUI: " << RED_TXT << inputUser << RESET_TXT << std::endl;
            return;
        }
        _clients[fd].getSocket().write("suc\n");
    } else if (_clients[fd].getCmdBuffer().size() < 10) {
        auto it = _playerCommands.find(cmdVec[0]);
        if (it != _playerCommands.end()) {
            _clients[fd].addToBuffer(cmdVec);
            std::cout << RED_TXT << "[DEBUG]" << RESET_TXT << " Command received from Player: " << RED_TXT << inputUser << RESET_TXT << std::endl;
            return;
        }
        _clients[fd].getSocket().write("ko : unknown command \"" + cmdVec[0]
        + "\"\r\n");
    }
}

int Server::checkPlayerId(const std::vector<std::string> &args, int fd)
{
    if (args.size() != 2 || args[1].front() != '#' || args[1].size() <= 1) {
        _clients[fd].getSocket().write("sbp\n");
        return -84;
    }
    int pFd = std::stoi(args[1].c_str() + 1);
    if (_players.find(pFd) == _players.end()) {
       _clients[fd].getSocket().write("sbp\n");
       return -84;
    }
    return pFd;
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
        if (it->second.getClientTeam() == "GRAPHIC") {
            auto cmd = _graphicCommands.find(cmdVec[0]);
            cmd->second(it->first, cmdVec);
            it->second.getCmdBuffer().pop_front();
        } else if (_players.find(it->first) != _players.end() &&
            !_players[it->first].getIsBusy()) {
            auto player = _players.find(it->first);
            if (cmdVec[0] == "Incantation") {
                zappy::Tile &tile = _tiles[{player->second.getX(), player->second.getY()}];
                if (!_playerCommandsHandler.beginIncantation(player->second, tile, _players)) {
                    it->second.getSocket().write("ko\n");
                    it->second.getCmdBuffer().pop_front();
                    continue;
                }
                it->second.getSocket().write("Elevation underway\n");
                std::string picCmd = "pic " + std::to_string(player->second.getX()) + " " + 
                                     std::to_string(player->second.getY()) + " " + 
                                     std::to_string(player->second.getLevel());
                for (const auto& p : _players) {
                    if (p.second.getX() == player->second.getX() && 
                        p.second.getY() == player->second.getY() && 
                        p.second.getLevel() == player->second.getLevel()) {
                        picCmd += " #" + std::to_string(p.first);
                    }
                }
                picCmd += "\n";
                writeToAllGui(picCmd);
            }
            player->second.setIsBusy(true);
            player->second.setCurrentCommand(cmdVec);
            player->second.setActionEndTime(std::chrono::steady_clock::now() +
                std::chrono::duration_cast<std::chrono::milliseconds>
                (std::chrono::duration<double>(getActionDuration(cmdVec[0]))));
            if (cmdVec[0] == "Fork")
                writeToAllGui(_graphicCommandsHandler.pfk(player->second));
            it->second.getCmdBuffer().pop_front();
            std::cout << RED_TXT << "[DEBUG]" << RESET_TXT << " Client: " << it->first << ", Commands START of chrono: " << cmdVec[0] << std::endl;
        }
    }
}

void Server::writeToAllGui(const std::string &message)
{
    for (auto &it : _clients)
        if (it.second.getClientTeam() == "GRAPHIC")
            it.second.getSocket().write(message);
}