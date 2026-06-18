/*
** EPITECH PROJECT, 2026
** G-YEP-400-PAR-4-1-zappy-19
** File description:
** server
*/

#include "Server.hpp"
#include <algorithm>

Server::Server(int port, int width, int height, const std::vector<std::string> &teamNames, int clientsNb, int freq): 
    _port(port), _width(width), _height(height), _teamNames(teamNames), _clientsNb(clientsNb), _freq(freq)
{
    _serverSocket.create();
    _serverSocket.setReuseAddr();
    _serverSocket.bind(_port);
    _serverSocket.listen();
    registerGuiCommands();
    registerPlayerCommands();
    for (const auto &teamName : _teamNames)
        _teams[teamName] = zappy::Team(teamName, _clientsNb);
    for (int y = 0; y < _height; ++y) {
        for (int x = 0; x < _width; ++x) {
            _tiles[{x, y}] = zappy::Tile(x, y);
        }
    }
    
};

Server::Server(): _port(0), _width(0), _height(0), _clientsNb(0), _freq(100) {};

Server::~Server()
{
    _serverSocket.close();
    for (auto& [fd, socket] : _clients)
        socket.getSocket().close();
}

int Server::startServer()
{
    setupPoll();
    setupWorld();
    while (_running) {
        pollLoop();
        processRequests();
        processGameLogic();
    }
    return 0;
}

void Server::loopHunger()
{
    auto now = std::chrono::steady_clock::now();

    // Loop pour checker si les joueurs ont faim et les supprimer si nécessaire (sont morts)
    for (auto it = _players.begin(); it != _players.end();) {
        int fd = it->first;
        zappy::Player &player = it->second;
        // Initialisation automatique au premier passage si le timer est à zéro
        if (player.getNextHungerTime() == std::chrono::steady_clock::time_point()) {
            double durationSeconds = FOOD_TIMER / static_cast<double>(_freq);
            player.setNextHungerTime(now + std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::duration<double>(durationSeconds)));
        }
        if (player.getNextHungerTime() <= now) {
            player.setFood(player.getFood() - 1);
            if (player.getFood() <= 0) {
                _clients[fd].getSocket().write("dead\n");
                removeClient(fd);
                it = _players.erase(it);
                continue;
            } else {
                double durationSeconds = FOOD_TIMER / static_cast<double>(_freq);
                player.setNextHungerTime(now + std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::duration<double>(durationSeconds)));
            }
        }
        it++;
    }
    return;
}

void Server::processGameLogic()
{
    loopHunger();
    return;
}
