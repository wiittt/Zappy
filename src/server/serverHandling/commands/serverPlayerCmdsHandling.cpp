/*
** EPITECH PROJECT, 2026
** G-YEP-400-PAR-4-1-zappy-19 [WSL: Ubuntu]
** File description:
** serverPlayerCmdsHandling
*/

#include "Server.hpp"
#include "Utils.hpp"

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
                int currentLevel = player.getLevel();
                for (auto& p : _players) {
                    if (p.second.getX() == player.getX() && 
                        p.second.getY() == player.getY() && 
                        p.second.getLevel() == static_cast<size_t>(currentLevel)) {
                        p.second.setLevel(currentLevel + 1);
                        if (p.first != fd) {
                            _clients[p.first].getSocket().write("Current level: " + std::to_string(currentLevel + 1) + "\n");
                        }
                    }
                }
                response = "Current level: " + std::to_string(currentLevel + 1) + "\n";
                R = 'S';
                if (player.getLevel() == 8)
                    checkWinCondition();
            }
            _clients[fd].getSocket().write(response);
            writeToAllGui(_graphicCommandsHandler.pie(player.getX(), player.getY(), R));
        }
    };
}