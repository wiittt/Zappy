/*
** EPITECH PROJECT, 2025
** G-YEP-400-PAR-4-1-zappy-19
** File description:
** IProtocolManager.hpp
*/

#ifndef IPROTOCOLMANAGER_HPP_
#define IPROTOCOLMANAGER_HPP_

#include <string>
#include "../data/ZappyData.hpp"

namespace zappy::gui::protocol {
    class IProtocolManager {
    public:
        virtual ~IProtocolManager() = default;
        virtual void processMessage(const std::string& message, data::GameState& gameState) = 0;
    };
}

#endif /* !IPROTOCOLMANAGER_HPP_ */
