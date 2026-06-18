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
    // msz : Taille de la carte
    _graphicCommands["msz"] = [this](int fd, const std::vector<std::string>& args) {
        (void)args;
        std::string msg = "msz " + std::to_string(_width) + " " + std::to_string(_height) + "\n";
        _clients[fd].getSocket().write(msg);
    };

    // bct X Y : Contenu d'une case
    _graphicCommands["bct"] = [this](int fd, const std::vector<std::string>& args) {
        if (args.size() >= 3) {
            int x = std::stoi(args[1]);
            int y = std::stoi(args[2]);
            if (x >= 0 && x < _width && y >= 0 && y < _height) {
                zappy::Tile &t = _tiles[{x, y}];
                std::string msg = "bct " + std::to_string(x) + " " + std::to_string(y) + " " +
                    std::to_string(t.getResourceQuantity("food")) + " " +
                    std::to_string(t.getResourceQuantity("linemate")) + " " +
                    std::to_string(t.getResourceQuantity("deraumere")) + " " +
                    std::to_string(t.getResourceQuantity("sibur")) + " " +
                    std::to_string(t.getResourceQuantity("mendiane")) + " " +
                    std::to_string(t.getResourceQuantity("phiras")) + " " +
                    std::to_string(t.getResourceQuantity("thystame")) + "\n";
                _clients[fd].getSocket().write(msg);
            }
        }
    };

    // mct : Contenu de toute la carte (boucle sur bct)
    _graphicCommands["mct"] = [this](int fd, const std::vector<std::string>& args) {
        (void)args;
        for (int y = 0; y < _height; ++y) {
            for (int x = 0; x < _width; ++x) {
                std::vector<std::string> mockArgs = {"bct", std::to_string(x), std::to_string(y)};
                _graphicCommands["bct"](fd, mockArgs); 
            }
        }
    };

    // tna : Nom des équipes
    _graphicCommands["tna"] = [this](int fd, const std::vector<std::string>& args) {
        (void)args;
        for (const auto &team : _teamNames) {
            _clients[fd].getSocket().write("tna " + team + "\n");
        }
    };
    // pdi : Un joueur est mort
    _graphicCommands["pdi"] = [this](int fd, const std::vector<std::string>& args) {
        if (args.size() >= 2) {
            std::string idStr = args[1];
            if (!idStr.empty() && idStr[0] == '#') {
                int id = std::stoi(idStr.substr(1));
                _players.erase(id);
                _clients[fd].getSocket().write("pdi " + std::to_string(id) + "\n");
            } else if (!idStr.empty()) {
                int id = std::stoi(idStr);
                _players.erase(id);
                _clients[fd].getSocket().write("pdi " + std::to_string(id) + "\n");
            }
        }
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
        }
    };
    _playerCommands["Right"] = [this](int fd, const std::vector<std::string>& args) {
        (void)args;
        if (_players.find(fd) != _players.end()) {
            zappy::Player &player = _players[fd];
            std::string response = _playerCommandsHandler.right(player);
            _clients[fd].getSocket().write(response);
        }
    };
    _playerCommands["Left"] = [this](int fd, const std::vector<std::string>& args) {
        (void)args;
        if (_players.find(fd) != _players.end()) {
            zappy::Player &player = _players[fd];
            std::string response = _playerCommandsHandler.left(player);
            _clients[fd].getSocket().write(response);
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
        it->second.getCmdBuffer().pop_front();
        if (it->second.getClientTeam() == "GRAPHIC") {
            auto cmd = _graphicCommands.find(cmdVec[0]);
            (void)cmd;
            // exec gui command
        } else {
            auto cmd = _playerCommands.find(cmdVec[0]);
            cmd->second(it->first, cmdVec);
        }
    }
}