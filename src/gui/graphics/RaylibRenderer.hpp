/*
** EPITECH PROJECT, 2025
** G-YEP-400-PAR-4-1-zappy-19
** File description:
** RaylibRenderer.hpp
*/

#ifndef ZAPPY_RAYLIBRENDERER_HPP
#define ZAPPY_RAYLIBRENDERER_HPP

#include "IRenderer.hpp"
#include <raylib.h>

namespace zappy::gui::graphics {
    class RaylibRenderer : public IRenderer {
    public:
        RaylibRenderer();
        ~RaylibRenderer() override;

        void init(int width, int height, const std::string& title) override;
        void close() override;
        void draw(const data::GameState& gameState) override;
        bool shouldClose() const override;

    private:
        Camera3D camera_;
        
        void drawMap(const data::GameState& gameState);
        void drawResources(int x, int y, const data::Inventory& inv);
        void drawPlayers(const data::GameState& gameState);
    };
}

#endif //ZAPPY_RAYLIBRENDERER_HPP
