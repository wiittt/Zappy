/*
** EPITECH PROJECT, 2026
** G-YEP-400-PAR-4-1-zappy-19 [WSL: Ubuntu]
** File description:
** worldHandling
*/

#include "Server.hpp"
#include "Utils.hpp"

void Server::checkWinCondition()
{
    for (const auto &team : _teams) {
        if (team.second.getCurrentPlayers() < 6)
            continue;
        int MaxLvlPlayers = 0;
        std::string teamName = team.second.getName();
        for (const auto &player : _players) {
            if (player.second.getTeamName() == teamName && player.second.getLevel() == 8)
                MaxLvlPlayers++;
        }
        if (MaxLvlPlayers >= 6) {
            std::cout << RED_TXT << "[DEBUG]" << RESET_TXT << " Team " << GREEN_TXT << teamName << RESET_TXT << " has won the game" << std::endl;
            writeToAllGui("seg " + teamName + "\n");
            _running = false;
            return;
        }
    }
    return;
}

void Server::updateCurrentRessourceQuantity()
{
    _currentRessourceQuantity["food"] = 0.0;
    _currentRessourceQuantity["linemate"] = 0.0;
    _currentRessourceQuantity["deraumere"] = 0.0;
    _currentRessourceQuantity["sibur"] = 0.0;
    _currentRessourceQuantity["mendiane"] = 0.0;
    _currentRessourceQuantity["phiras"] = 0.0;
    _currentRessourceQuantity["thystame"] = 0.0;

    for (const auto &tile : _tiles) {
        const auto &content = tile.second.getContent();
        for (const auto &item : content) {
            if (_currentRessourceQuantity.find(item.first) != _currentRessourceQuantity.end())
                _currentRessourceQuantity[item.first] += item.second;
        }
    }
}

void Server::spawnRessources()
{
    static std::unordered_map<std::string, double> densityTab = {
        {"food", 0.5}, {"linemate", 0.3}, {"deraumere", 0.15}, {"sibur", 0.1},
        {"mendiane", 0.1}, {"phiras", 0.08}, {"thystame", 0.05}
    };
    static std::unordered_map<std::string, double> resourceQuantity = {
        {"food", _width * _height * densityTab["food"]},
        {"linemate", _width * _height * densityTab["linemate"]},
        {"deraumere", _width * _height * densityTab["deraumere"]},
        {"sibur", _width * _height * densityTab["sibur"]},
        {"mendiane", _width * _height * densityTab["mendiane"]},
        {"phiras", _width * _height * densityTab["phiras"]},
        {"thystame", _width * _height * densityTab["thystame"]}
    };
    updateCurrentRessourceQuantity();
    srand(time(nullptr));
    for (auto &quantity : resourceQuantity) {
        for (int ressources = quantity.second - _currentRessourceQuantity[quantity.first]; ressources > 0;) {
            for (auto &x : _tiles) {
                if (ressources <= 0)
                    break;
                int randomValue = rand() % 100;
                if (randomValue <= (densityTab[quantity.first] * 100)) {
                    std::cout << RED_TXT << "[DEBUG]" << RESET_TXT << " Spawned " << GREEN_TXT << quantity.first << RESET_TXT << " at tile (" << x.first.first << ", " << x.first.second << ")" << std::endl;
                    _tiles[{x.first.first, x.first.second}].addContent(quantity.first, 1);
                    writeToAllGui(_graphicCommandsHandler.bct(_tiles[{x.first.first, x.first.second}]));
                    std::cout << RED_TXT << "[DEBUG]" << RESET_TXT << " Tile (" << x.first.first << ", " << x.first.second << ") now has " << GREEN_TXT << _tiles[{x.first.first, x.first.second}].getTileContent() << RESET_TXT << " " << GREEN_TXT << quantity.first << RESET_TXT << std::endl;
                    ressources--;
                }
            }
        }
    }
}

void Server::spawnEggs()
{
    srand(time(nullptr));
    for (auto &team : _teams) {
        for (int i = 0; i < _clientsNb; i++) {
            size_t x = rand() % _width;
            size_t y = rand() % _height;
            team.second.addEgg(x, y);
            std::cout << RED_TXT << "[DEBUG]" << RESET_TXT << " Spawned egg for team " << GREEN_TXT << team.second.getName() << RESET_TXT << " at tile x:" << x << " y:" << y << std::endl;
        }
    }
}

void Server::setupWorld()
{
    _actionsDuration = {
        {"Forward", 7.0}, {"Right", 7.0}, {"Left", 7.0}, {"Look", 7.0},
        {"Inventory", 1.0}, {"Broadcast", 7.0}, {"Connect_nbr", 0.0}, {"Fork", 42.0},
        {"Eject", 7.0}, {"Take", 7.0}, {"Set", 7.0}, {"Incantation", 300.0}};
    _currentRessourceQuantity = {
        {"food", 0.0}, {"linemate", 0.0}, {"deraumere", 0.0}, {"sibur", 0.0},
        {"mendiane", 0.0}, {"phiras", 0.0}, {"thystame", 0.0}
    };
    spawnEggs();
    spawnRessources();
    return;
}

void Server::loopHunger()
{
    auto now = std::chrono::steady_clock::now();
    std::vector<int> playersToRemove;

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
            player.removeFromInventory("food", 1);
            if (player.getItemQuantity("food") <= 0) {
                playersToRemove.push_back(fd);
            } else {
                double durationSeconds = FOOD_TIMER / static_cast<double>(_freq);
                player.setNextHungerTime(now + std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::duration<double>(durationSeconds)));
            }
        }
        it++;
    }
    for (const auto &fd : playersToRemove) {
        _clients[fd].getSocket().write("dead\n");
        removeClient(fd);
    }
    return;
}

double Server::getActionDuration(const std::string &action)
{
    if (_actionsDuration.find(action) != _actionsDuration.end())
        return (_actionsDuration[action] / _freq);
    return 0;
}

void Server::loopAction()
{
    auto now = std::chrono::steady_clock::now();

    for (auto &it : _players) {
        if (!it.second.getIsBusy() || it.second.getActionEndTime() > now)
            continue;
        const std::vector<std::string> &cmdVec = it.second.getCurrentCommand();
        auto cmd = _playerCommands.find(cmdVec[0]);
        if (cmd != _playerCommands.end())
            cmd->second(it.first, cmdVec);
        std::cout << RED_TXT << "[DEBUG]" << RESET_TXT << " Client: " << it.first << ", Commands END of chrono: " << cmdVec[0] << std::endl;
        it.second.setIsBusy(false);
        it.second.removeCurrentCommand();
    }
    return;
}

void Server::checkRessources()
{
    auto now = std::chrono::steady_clock::now();

    if (_nextRessourceSpawnTime == std::chrono::steady_clock::time_point()) {
        _nextRessourceSpawnTime = now + std::chrono::duration_cast<std::chrono::milliseconds>
        (std::chrono::duration<double>(RESSOURCE_SPAWN_TIMER / static_cast<double>(_freq)));
    }
    if (_nextRessourceSpawnTime <= now) {
        spawnRessources();
        _nextRessourceSpawnTime = now + std::chrono::duration_cast<std::chrono::milliseconds>
            (std::chrono::duration<double>(RESSOURCE_SPAWN_TIMER / static_cast<double>(_freq)));
    }
    return;
}

void Server::processGameLogic()
{
    loopHunger();
    loopAction();
    checkRessources();
    return;
}
