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

void Server::registerPlayerCommands()
{
    _playerCommands["Forward"] = [this](int fd, const std::vector<std::string>& args) {
        (void)args;
        if (_players.find(fd) != _players.end()) {
            zappy::Player &player = _players[fd];
            std::string response = _playerCommandsHandler.forward(player, _width, _height, _tiles);
            _clients[fd].getSocket().write(response);
            writeToAllGui(_graphicCommandsHandler.ppo(_players[fd]));
        }
    };
    _playerCommands["Right"] = [this](int fd, const std::vector<std::string>& args) {
        (void)args;
        if (_players.find(fd) != _players.end()) {
            zappy::Player &player = _players[fd];
            std::string response = _playerCommandsHandler.right(player);
            _clients[fd].getSocket().write(response);
            writeToAllGui(_graphicCommandsHandler.ppo(_players[fd]));
        }
    };
    _playerCommands["Left"] = [this](int fd, const std::vector<std::string>& args) {
        (void)args;
        if (_players.find(fd) != _players.end()) {
            zappy::Player &player = _players[fd];
            std::string response = _playerCommandsHandler.left(player);
            _clients[fd].getSocket().write(response);
            writeToAllGui(_graphicCommandsHandler.ppo(_players[fd]));
        }
    };
    _playerCommands["Broadcast"] = [this](int fd, const std::vector<std::string>& args) {
        if (_players.find(fd) != _players.end()) {
            zappy::Player &player = _players[fd];
            std::string text = args.size() > 1 ? args[1] : "";
            for (size_t i = 2; i < args.size(); ++i)
                text += " " + args[i];
            std::string response = _playerCommandsHandler.broadcast(player, text, _clients, _players, _width, _height);
            _clients[fd].getSocket().write(response);
            writeToAllGui(_graphicCommandsHandler.pbc(fd, text));
        }
    };
    _playerCommands["Connect_nbr"] = [this](int fd, const std::vector<std::string>& args) {
        (void)args;
        _clients[fd].getSocket().write(std::to_string(_teams[_players[fd].getTeamName()].getFreeSlots()) + "\n");
    };
    _playerCommands["Eject"] = [this](int fd, const std::vector<std::string>& args) {
        (void)args;
        if (_players.find(fd) != _players.end()) {
            _clients[fd].getSocket().write(_playerCommandsHandler.eject(_players[fd],
                _tiles, _clients, _players, _width, _height));
            for (auto &team : _teams) {
                std::vector<zappy::Egg> &teamEggs = team.second.getEggs();
                for (size_t i = 0; i < teamEggs.size(); i++) {
                    if (teamEggs[i].getX() == _players[fd].getX() && teamEggs[i].getY() == _players[fd].getY()) {
                        writeToAllGui(_graphicCommandsHandler.edi(teamEggs[i].getUuid()));
                        _tiles[{teamEggs[i].getX(), teamEggs[i].getY()}].removeContent("egg", 1);
                        teamEggs.erase(teamEggs.begin() + i);
                        i--;
                    }
                }
            }
        }
    };
    _playerCommands["Fork"] = [this](int fd, const std::vector<std::string>& args) {
        (void)args;
        _clients[fd].getSocket().write(_playerCommandsHandler.fork(_players[fd], _teams));
        zappy::Egg &egg = _teams[_players[fd].getTeamName()].getLastEgg();
        _tiles[{egg.getX(), egg.getY()}].addContent("egg", 1);
        writeToAllGui(_graphicCommandsHandler.enw(egg, _players[fd]));
    };
    _playerCommands["Take"] = [this](int fd, const std::vector<std::string>& args) {
        (void)args;
        std::string object = args[1].substr(1, args[1].size() - 2);
        std::string response = _playerCommandsHandler.takeObject(_players[fd],
            object, _tiles[{_players[fd].getX(), _players[fd].getY()}]);
        _clients[fd].getSocket().write(response);
        if (response == "ok\n")
            writeToAllGui(_graphicCommandsHandler.pgt(_players[fd], object));
    };
    _playerCommands["Set"] = [this](int fd, const std::vector<std::string>& args) {
        (void)args;
        std::string object = args[1].substr(1, args[1].size() - 2);
        std::string response = _playerCommandsHandler.setObject(_players[fd],
            object, _tiles[{_players[fd].getX(), _players[fd].getY()}]);
        _clients[fd].getSocket().write(response);
        if (response == "ok\n")
            writeToAllGui(_graphicCommandsHandler.pdr(_players[fd], object));
    };
    _playerCommands["Look"] = [this](int fd, const std::vector<std::string> &args) {
        (void)args;
        if (_players.find(fd) != _players.end()) {
            zappy::Player &player = _players[fd];
            std::string response = _playerCommandsHandler.look(player, _width, _height, _tiles);
            _clients[fd].getSocket().write(response);
        }
    };
    _playerCommands["Inventory"] = [this](int fd, const std::vector<std::string> &args) {
        (void)args;
        if (_players.find(fd) != _players.end()) {
            zappy::Player &player = _players[fd];
            std::string response = _playerCommandsHandler.inventory(player);
            _clients[fd].getSocket().write(response);
        }
    };
    _playerCommands["Incantation"] = [this](int fd, const std::vector<std::string> &args) {
        (void)args;
        if (_players.find(fd) != _players.end()) {
            zappy::Player &player = _players[fd];
            char R = 'F';
            zappy::Tile &tile = _tiles[{player.getX(), player.getY()}];
            std::string response = _playerCommandsHandler.incantation(player, tile, _players);
            if (response == "ok\n") {
                response = "Current level: " + std::to_string(player.getLevel()) + "\n";
                player.setLevel(player.getLevel() + 1);
                R = 'S';
                if (player.getLevel() == 8)
                    checkWinCondition();
            }
            _clients[fd].getSocket().write(response);
            writeToAllGui(_graphicCommandsHandler.pie(player.getX(), player.getY(), R));
        }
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
                it->second.getSocket().write("elevation underway\n");
                writeToAllGui(_graphicCommandsHandler.pic(player->second.getX(),
                    player->second.getY(), player->second.getLevel(), it->first));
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