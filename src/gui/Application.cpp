/*
** EPITECH PROJECT, 2025
** G-YEP-400-PAR-4-1-zappy-19
** File description:
** Application.cpp
*/

#include "Application.hpp"
#include <iostream>
#include <string>
#include <memory>
#include "core/Core.hpp"
#include "network/NetworkClient.hpp"
#include "protocol/ProtocolManager.hpp"
#include "graphics/RaylibRenderer.hpp"

namespace zappy::gui {

int Application::run(int argc, char** argv)
{
    int port = -1;
    std::string host = DEFAULT_HOST;

    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "-p" && i + 1 < argc) {
            port = std::stoi(argv[++i]);
        } else if (arg == "-h" && i + 1 < argc) {
            host = argv[++i];
        }
    }

    if (port == -1) {
        std::cerr << "Usage: " << argv[0] << " -p port [-h machine]\n";
        return 84;
    }

    try {
        auto network = std::make_unique<network::NetworkClient>();
        auto protocol = std::make_unique<protocol::ProtocolManager>();
        auto renderer = std::make_unique<graphics::RaylibRenderer>();

        core::Core core(std::move(network), std::move(protocol), std::move(renderer));
        core.run(host, port);
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << '\n';
        return 84;
    }
    return 0;
}

}
