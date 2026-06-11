/*
** EPITECH PROJECT, 2025
** G-YEP-400-PAR-4-1-zappy-19
** File description:
** IRenderer.hpp
*/

#ifndef IRENDERER_HPP_
#define IRENDERER_HPP_

#include "../data/ZappyData.hpp"

namespace zappy::gui::graphics {
    class IRenderer {
    public:
        virtual ~IRenderer() = default;
        virtual void init(int width, int height, const std::string& title) = 0;
        virtual void close() = 0;
        virtual void draw(const data::GameState& gameState) = 0;
        virtual bool shouldClose() const = 0;
    };
}

#endif /* !IRENDERER_HPP_ */
