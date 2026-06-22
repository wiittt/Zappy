/*
** EPITECH PROJECT, 2026
** G-YEP-400-PAR-4-1-zappy-19
** File description:
** Server
*/

#ifndef SERVER_HPP_
#define SERVER_HPP_

#include <vector>
#include <string>
#include "Socket.hpp"
#include "Client.hpp"
#include <unordered_map>
#include <Player.hpp>
#include <functional>
#include <Team.hpp>
#include <poll.h>
#include "PlayerCommands.hpp"
#include <utility>
#include <Tile.hpp>
#include "GraphicCommands.hpp"
#include <iostream>
#include "Egg.hpp"

#define FOOD_TIMER 126.0
#define RESSOURCE_SPAWN_TIMER 20.0

class Server {
    public:
        Server();
        Server(int port, int width, int height, const std::vector<std::string> &teamNames, int clientsNb, int freq);
        ~Server();

        // Le constructeur de copie est implicitement supprimé car "server::Socket" n'est pas copiable (dans le parsing du server).
        // Donc on autorise explicitement le déplacement pour pouvoir retourner l'instance de Server par valeur (donc tout son contenu avec).
        Server(Server &&) noexcept = default;
        Server &operator=(Server &&) noexcept = default;

        static Server parsingServer(const int ac, char *const *av);
    
        // Server Handling
        int startServer();
        void setupPoll();
        void setupWorld();
        void pollLoop();
        void checkActivity();
        void acceptNewClient();
        void handleClientData(size_t index);
        void dispatchCommand(int fd, const std::string &inputUser);
        void removeClient(int fd);
        void registerGuiCommands();
        void registerPlayerCommands();
        std::vector<std::string> parseCommand(const std::string &inputUser);
        void setPlayerTeamAndInit(std::string teamName, int fd);
        void processRequests();
        void processGameLogic();
        int computeNextTimeout();
        void loopHunger();
        void loopAction();
        double getActionDuration(const std::string &action);
        void writeToAllGui(const std::string &message);
        int checkPlayerId(const std::vector<std::string> &args, int fd);
        void spawnRessources();
        void checkRessources();
        void updateCurrentRessourceQuantity();


        // Setters
        void setPort(int port) { _port = port; }
        void setWidth(int width) { _width = width; }
        void setHeight(int height) { _height = height; }
        void setTeamNames(char const *teamName) { if (teamName) _teamNames.push_back(std::string(teamName)); }
        void setClientsNb(int clientsNb) { _clientsNb = clientsNb; }
        void setFreq(int freq) { _freq = freq; }
        
        // Getters
        int getPort(void) const { return _port; }
        int getWidth(void) const { return _width; }
        int getHeight(void) const { return _height; }
        const std::vector<std::string> &getTeamNames(void) const { return _teamNames; }
        int getClientsNb(void) const { return _clientsNb; }
        int getFreq(void) const { return _freq; }

    private:
        int _port;
        int _width;
        int _height;
        std::vector<std::string> _teamNames;
        int _clientsNb;
        int _freq;
        bool _running;
        server::Socket _serverSocket;
        std::vector<struct pollfd> _pollFds;
        std::unordered_map<std::string, zappy::Team> _teams;
        std::unordered_map<int, server::Client> _clients;
        std::unordered_map<int, zappy::Player> _players;
        zappy::PlayerCommands _playerCommandsHandler;
        zappy::GraphicCommands _graphicCommandsHandler;
        std::unordered_map<std::string, std::function<void(int, const std::vector<std::string>&)>> _graphicCommands;
        std::unordered_map<std::string, std::function<void(int, const std::vector<std::string>&)>> _playerCommands;
        std::map<std::pair<size_t, size_t>, zappy::Tile> _tiles;
        std::unordered_map<std::string, double> _actionsDuration;
        std::vector<zappy::Egg> _eggs;
        std::chrono::steady_clock::time_point _nextRessourceSpawnTime;
        std::unordered_map<std::string, double> _currentRessourceQuantity;
        int sleepTime;
};

#endif /* !SERVER_HPP_ */
