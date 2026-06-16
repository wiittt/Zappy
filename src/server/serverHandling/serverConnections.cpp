/*
** EPITECH PROJECT, 2026
** G-YEP-400-PAR-4-1-zappy-19 [WSL: Ubuntu]
** File description:
** serverConnections
*/

#include "Server.hpp"

void Server::setupPoll()
{
    struct pollfd pfd = {_serverSocket.getFd(), POLLIN, 0};

    _pollFds.push_back(pfd);
    _running = true;
}

void Server::pollLoop()
{
    if (poll(_pollFds.data(), _pollFds.size(), -1) < 0) {
        _running = false;
        return;
    }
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
    if (_players.find(fd) != _players.end())
        _players.erase(fd);
    std::erase_if(_pollFds, [fd](const struct pollfd& pfd) { return pfd.fd == fd; });
}

void Server::setPlayerTeamAndInit(std::string teamName, int fd)
{
    // If the client is GUI
    if (teamName == "GRAPHIC") {
         _clients[fd].getSocket().write(std::to_string(1) + "\n");
        _clients[fd].setClientTeam(teamName);
        _graphicClients.try_emplace(fd);
        std::string mapSize = std::to_string(_width) + " ";
        mapSize += std::to_string(_height) + "\n";
        _clients[fd].getSocket().write(mapSize);
        return;
    }
    // Check if team exists and gives client a player class
    for (auto &it : _teamNames) {
        if (it == teamName) {
            int slotsFree = _teams[teamName].getMaxPlayers() - _teams[teamName].getCurrentPlayers();
            _clients[fd].getSocket().write(std::to_string(slotsFree) + "\n");
            if (slotsFree >=1) {
                _players.try_emplace(fd, 0, 0, teamName, fd);
                _clients[fd].setClientTeam(teamName);
                std::string mapSize = std::to_string(_width) + " ";
                mapSize += std::to_string(_height) + "\n";
                _clients[fd].getSocket().write(mapSize);
                _teams[teamName].addCurrentPlayers(1);
                return;
            }
        }
    }
    _clients[fd].getSocket().write("ko unknown team \"" + teamName + "\"\n");
}