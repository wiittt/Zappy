/*
** EPITECH PROJECT, 2025
** G-YEP-400-PAR-4-1-zappy-19
** File description:
** Application.hpp
*/

#ifndef APPLICATION_HPP_
#define APPLICATION_HPP_

#include <string>
static constexpr std::string DEFAULT_HOST = "127.0.0.1";
namespace zappy::gui {
    class Application {
    public:
        static int run(int argc, char** argv);
    };
}

#endif /* !APPLICATION_HPP_ */
