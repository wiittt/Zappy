/*
** EPITECH PROJECT, 2025
** G-YEP-400-PAR-4-1-zappy-19
** File description:
** RaylibRenderer.cpp
*/

#include "RaylibRenderer.hpp"

namespace zappy::gui::graphics {

RaylibRenderer::RaylibRenderer() = default;

RaylibRenderer::~RaylibRenderer()
{
    close();
}

void RaylibRenderer::init(int width, int height, const std::string& title)
{
    InitWindow(width, height, title.c_str());
    SetTargetFPS(60);
}

void RaylibRenderer::close()
{
    if (IsWindowReady()) {
        CloseWindow();
    }
}

bool RaylibRenderer::shouldClose() const
{
    return WindowShouldClose();
}

Vector2 RaylibRenderer::cartesianToIsometric(int x, int y)
{
    return {
        static_cast<float>(x - y) * 32.0f,
        static_cast<float>(x + y) * 16.0f
    };
}

void RaylibRenderer::draw(const data::GameState& gameState)
{
    BeginDrawing();
    ClearBackground(RAYWHITE);
    
    for (int y = 0; y < gameState.mapHeight; ++y) {
        for (int x = 0; x < gameState.mapWidth; ++x) {
            Vector2 iso = cartesianToIsometric(x, y);
            DrawRectangleLines(400 + iso.x, 100 + iso.y, 32, 16, BLACK);
        }
    }
    EndDrawing();
}

}
