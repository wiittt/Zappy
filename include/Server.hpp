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

class Server {
    public:
        Server(int port, int width, int height, const std::vector<std::string> &teamNames, int clientsNb, int freq): 
            _port(port), _width(width), _height(height), _teamNames(teamNames), _clientsNb(clientsNb), _freq(freq) {};
        Server(): _port(0), _width(0), _height(0), _clientsNb(0), _freq(100) {};
        ~Server() = default;

        static Server parsingServer(const int ac, char *const *av);

        void setPort(int port) { _port = port; }
        void setWidth(int width) { _width = width; }
        void setHeight(int height) { _height = height; }
        void setTeamNames(char const *teamName) { if (teamName) _teamNames.push_back(std::string(teamName)); }
        void setClientsNb(int clientsNb) { _clientsNb = clientsNb; }
        void setFreq(int freq) { _freq = freq; }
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
};

#endif /* !SERVER_HPP_ */
