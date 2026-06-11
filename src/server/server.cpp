/*
** EPITECH PROJECT, 2026
** G-YEP-400-PAR-4-1-zappy-19
** File description:
** server
*/

#include "Server.hpp"
#include <algorithm>
#include "Server.hpp"
#include "poll.h"

Server::Server(int port, int width, int height, const std::vector<std::string> &teamNames, int clientsNb, int freq): 
    _port(port), _width(width), _height(height), _teamNames(teamNames), _clientsNb(clientsNb), _freq(freq)
{
    _serverSocket.create();
    _serverSocket.setReuseAddr();
    _serverSocket.bind(_port);
    _serverSocket.listen();
    registerGuiCommands();
    registerPlayerCommands();
};

Server::Server(): _port(0), _width(0), _height(0), _clientsNb(0), _freq(0) {};

Server::~Server()
{
    _serverSocket.close();
    for (auto& [fd, socket] : _clients)
        socket.getSocket().close();
}

int Server::startServer()
{
    setupPoll();
    while (_running) {
        pollLoop();
    }
    return 0;
}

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
        server::Client newClient("None");
        newClient.setSocket(newClientSocket);
        _clients.emplace(fd, newClient);
        _clients[fd].getSocket().write("WELCOME\n");
    }
}

void Server::setPlayerTeamAndInit(std::string teamName, int fd)
{
    // If the client is GUI
    if (teamName == "GRAPHIC") {
         _clients[fd].getSocket().write(1 + "\n");
        _clients[fd].setClientTeam(teamName);
        zappy::GraphicClient newGui;
        _graphicClients.emplace(fd, newGui);
        std::string mapSize = _width + " ";
        mapSize += _height + "\n";
        _clients[fd].getSocket().write(mapSize);
        return;
    }
    // Check if team exists and gives client a player class
    for (auto &it : _teamNames) {
        if (it == teamName) {
            int slotsFree = _teams[teamName].getMaxPlayers() - _teams[teamName].getCurrentPlayers();
            _clients[fd].getSocket().write(slotsFree + "\n");
            if (slotsFree >=1) {
                zappy::Player newPlayer(0, 0, teamName);                                        // A changer en position des oeufs
                _players.emplace(fd, newPlayer);
                _clients[fd].setClientTeam(teamName);
                std::string mapSize = _width + " ";
                mapSize += _height + "\n";
                _clients[fd].getSocket().write(mapSize);
                _teams[teamName].addCurrentPlayers(1);
                return;
            }
        }
    }
    _clients[fd].getSocket().write("ko unknown team \"" + teamName + "\"\n");
}

void Server::dispatchCommand(int fd, const std::string &inputUser)
{
    std::string cmdName;
    std::vector<std::string> args = parseCommand(inputUser, cmdName);
    
    if (_clients[fd].getClientTeam() == "None") {
        setPlayerTeamAndInit(cmdName, fd);
        return;
    } else if (_clients[fd].getClientTeam() == "GRAPHIC") {
        auto it = _graphicCommands.find(cmdName);
        if (it != _graphicCommands.end()) {
            it->second(fd, args);
            return;
        }
        _clients[fd].getSocket().write("suc\n");
    } else {
        auto it = _playerCommands.find(cmdName);
        if (it != _playerCommands.end()) {
            it->second(fd, args);
            return;
        }
        _clients[fd].getSocket().write("ko : unknown command \"" + cmdName
        + "\"\r\n");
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

std::vector<std::string> Server::parseCommand(const std::string &inputUser,
    std::string &cmd)
{
    std::vector<std::string> args;
    size_t pos = inputUser.find(' ');
    size_t i = 0;

    if (pos == std::string::npos) {
        cmd = inputUser;
        i = inputUser.size();
    } else {
        cmd = inputUser.substr(0, pos);
        i = pos;
    }
    while (i < inputUser.size()) {
        i = inputUser.find('"', i);
        if (i == std::string::npos)
            break;
        i++;
        size_t end = inputUser.find('"', i);
        if (end == std::string::npos)
            break;
        args.push_back(inputUser.substr(i, end - i));
        i = end + 1;
    }
    return args;
}