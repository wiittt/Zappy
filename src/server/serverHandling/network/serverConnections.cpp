/*
** EPITECH PROJECT, 2026
** G-YEP-400-PAR-4-1-zappy-19 [WSL: Ubuntu]
** File description:
** serverConnections
*/

#include "Server.hpp"
#include "Utils.hpp"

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
        std::cout << RED_TXT << "[DEBUG]" << RESET_TXT << " Sent to client (fd = " << fd << ") | " << CYAN_TXT << "WELCOME\\n" << RESET_TXT << std::endl;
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
    if (_players.find(fd) != _players.end()) {
        writeToAllGui(_graphicCommandsHandler.pdi(_players[fd]));
        std::string teamName = _players[fd].getTeamName();
        _tiles[{_players[fd].getX(), _players[fd].getY()}].removeContent("player", 1);
        _players.erase(fd);
        _teams[teamName].subCurrentPlayers(1);
        _teams[teamName].subMaxPlayers(1);
    }
    std::erase_if(_pollFds, [fd](const struct pollfd& pfd) { return pfd.fd == fd; });
}

void Server::setPlayerTeamAndInit(std::string teamName, int fd)
{
    // If the client is GUI
    if (teamName == "GRAPHIC") {
        _clients[fd].setClientTeam(teamName);
        return;
    }
    // Check if team exists and gives client a player class
    for (auto &it : _teamNames) {
        if (it == teamName) {
            int slotsFree = _teams[teamName].getMaxPlayers() - _teams[teamName].getCurrentPlayers();
            _clients[fd].getSocket().write(std::to_string(slotsFree) + "\n");
            if (slotsFree >= 1) {
                zappy::Egg &egg = _teams[teamName].getLastEgg();
                _players.try_emplace(fd, egg.getX(), egg.getY(), teamName, fd);
                _tiles[{egg.getX(), egg.getY()}].setContent("player", 1);
                _clients[fd].setClientTeam(teamName);
                std::string slotsStr = std::to_string(slotsFree - 1);
                _clients[fd].getSocket().write(std::to_string(slotsFree));
                _clients[fd].getSocket().write(std::to_string(_width) + " " + std::to_string(_height) + "\n");
                _teams[teamName].addCurrentPlayers(1);
                zappy::Player &p = _players[fd];
                writeToAllGui("ebo #" + egg.getUuid() + "\n");
                writeToAllGui(_graphicCommandsHandler.pnw(p));
                _teams[teamName].popEgg();
                return;
            }
        }
    }
    _clients[fd].getSocket().write("ko unknown team \"" + teamName + "\"\n");
}