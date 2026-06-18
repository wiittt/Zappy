/*
** EPITECH PROJECT, 2026
** G-YEP-400-PAR-4-1-zappy-19 [WSL: Ubuntu]
** File description:
** serverConnections
*/

#include "Server.hpp"

void Server::setupWorld()
{
    std::unordered_map<std::string, double> densityTab = {
        {"food", 0.5},
        {"linemate", 0.3},
        {"deraumere", 0.15},
        {"sibur", 0.1},
        {"mendiane", 0.1},
        {"phiras", 0.08},
        {"thystame", 0.05}
    };
    std::unordered_map<std::string, double> resourceQuantity = {
        {"food", _width * _height * densityTab["food"]},
        {"linemate", _width * _height * densityTab["linemate"]},
        {"deraumere", _width * _height * densityTab["deraumere"]},
        {"sibur", _width * _height * densityTab["sibur"]},
        {"mendiane", _width * _height * densityTab["mendiane"]},
        {"phiras", _width * _height * densityTab["phiras"]},
        {"thystame", _width * _height * densityTab["thystame"]}
    };

    srand(time(nullptr));
    for (auto &quantity : resourceQuantity ) {
        for (int ressources = quantity.second; ressources > 0; ) {
            for (auto &x : _tiles) {
                if (ressources <= 0)
                    break;
                int randomValue = rand() % 100;
                if (randomValue <= (densityTab[quantity.first] * 100)) {
                    _tiles[{x.first.first, x.first.second}].addContent(quantity.first, 1);
                    ressources--;
                }
            }
        }
    }
    return;
}

void Server::setupPoll()
{
    struct pollfd pfd = {_serverSocket.getFd(), POLLIN, 0};

    _pollFds.push_back(pfd);
    _running = true;
}

int Server::computeNextTimeout()
{
    auto now = std::chrono::steady_clock::now();
    std::chrono::steady_clock::time_point closestEvent = now + std::chrono::seconds(1);

    for (auto &[fd, player] : _players) {
        if (player.getNextHungerTime() < closestEvent)
            closestEvent = player.getNextHungerTime();
        if (player.getIsBusy() && player.getActionEndTime() < closestEvent)
            closestEvent = player.getActionEndTime();
    }
    if (closestEvent <= now)
        return 0;
    return std::chrono::duration_cast<std::chrono::milliseconds>(closestEvent - now).count();
}

void Server::pollLoop()
{
    auto timeout = computeNextTimeout();

    if (poll(_pollFds.data(), _pollFds.size(), timeout) < 0)
        return;
    checkActivity();
}

void Server::checkActivity()
{
    for (size_t i = 0; i < _pollFds.size(); ++i) {
        if (_pollFds[i].revents & POLLIN) {
            if (_pollFds[i].fd == _serverSocket.getFd())
                acceptNewClient();
            else
                handleClientData(i);
        }
    }
}

void Server::acceptNewClient()
{
    server::Socket newClientSocket = _serverSocket.accept();
    int fd = newClientSocket.getFd();

    if (fd >= 0) {
        struct pollfd pfd = {fd, POLLIN, 0};
        _pollFds.push_back(pfd);
        _clients.try_emplace(fd, "None", fd);
        _clients[fd].setSocket(newClientSocket);
        _clients[fd].getSocket().write("WELCOME\n");
    }
}

void Server::handleClientData(size_t index)
{
    int fd = _pollFds[index].fd;
    char buffer[1024] = {0};
    int bytesRead = _clients[fd].getSocket().read(buffer, sizeof(buffer) - 1);

    if (bytesRead <= 0) {
        removeClient(fd);
        return;
    }
    buffer[bytesRead] = '\0';
    std::string inputUser(buffer);
    while (!inputUser.empty() && inputUser.back() == '\n')
        inputUser.pop_back();
    if (!inputUser.empty())
        dispatchCommand(fd, inputUser);
}

void Server::removeClient(int fd)
{
    _clients[fd].getSocket().close();
    _clients.erase(fd);
    if (_graphicClients.find(fd) != _graphicClients.end())
        _graphicClients.erase(fd);
    if (_players.find(fd) != _players.end()) {
        _players.erase(fd);
        _teams[_players[fd].getTeamName()].subCurrentPlayers(1);
        _teams[_players[fd].getTeamName()].subMaxPlayers(1);
    }
    std::erase_if(_pollFds, [fd](const struct pollfd& pfd) { return pfd.fd == fd; });
}

void Server::setPlayerTeamAndInit(std::string teamName, int fd)
{
    // If the client is GUI
    if (teamName == "GRAPHIC") {
        _clients[fd].setClientTeam(teamName);
        _graphicClients.try_emplace(fd);
        std::string mapSize = "msz " + std::to_string(_width) + " ";
        mapSize += std::to_string(_height) + "\n";
        _clients[fd].getSocket().write(mapSize);
        return;
    }
    // Check if team exists and gives client a player class
    for (auto &it : _teamNames) {
        if (it == teamName) {
            int slotsFree = _teams[teamName].getMaxPlayers() - _teams[teamName].getCurrentPlayers();
            _clients[fd].getSocket().write(std::to_string(slotsFree) + "\n");
            if (slotsFree >= 1) {
                _players.try_emplace(fd, 0, 0, teamName, fd); // TODO: Gérer l'apparition aléatoire X,Y plus tard
                _clients[fd].setClientTeam(teamName);
                std::string slotsStr = std::to_string(slotsFree - 1) + "\n";
                
                _clients[fd].getSocket().write(std::to_string(slotsFree) + "\n");
                _clients[fd].getSocket().write(std::to_string(_width) + " " + std::to_string(_height) + "\n");
                _teams[teamName].addCurrentPlayers(1);
                
                zappy::Player &p = _players[fd];
                std::string pnwMsg = "pnw #" + std::to_string(fd) + " " + 
                                     std::to_string(p.getX()) + " " + 
                                     std::to_string(p.getY()) + " 1 1 " + 
                                     teamName + "\n";
                
                for (const auto &guiPair : _graphicClients) {
                    _clients[guiPair.first].getSocket().write(pnwMsg);
                }
                return;
            }
        }
    }
    _clients[fd].getSocket().write("ko unknown team \"" + teamName + "\"\n");
}