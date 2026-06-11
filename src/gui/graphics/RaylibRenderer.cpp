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

static void DrawIsometricTile(Vector2 center, float width, float height, Color color)
{
    Vector2 top = { center.x, center.y - height / 2.0f };
    Vector2 right = { center.x + width / 2.0f, center.y };
    Vector2 bottom = { center.x, center.y + height / 2.0f };
    Vector2 left = { center.x - width / 2.0f, center.y };

    DrawTriangle(top, left, bottom, color);
    DrawTriangle(top, bottom, right, color);

    // bordures de la case
    DrawLineEx(top, right, 1.5f, DARKGRAY);
    DrawLineEx(right, bottom, 1.5f, DARKGRAY);
    DrawLineEx(bottom, left, 1.5f, DARKGRAY);
    DrawLineEx(left, top, 1.5f, DARKGRAY);
}

void RaylibRenderer::draw(const data::GameState& gameState)
{
    BeginDrawing();
    ClearBackground(Color{30, 30, 40, 255}); // sombre
    
    float offsetX = 400.0f;
    float offsetY = 150.0f;

    for (int y = 0; y < gameState.mapHeight; ++y) {
        for (int x = 0; x < gameState.mapWidth; ++x) {
            Vector2 iso = cartesianToIsometric(x, y);
            Vector2 tileCenter = { offsetX + iso.x, offsetY + iso.y };
            
            Color tileColor = ((x + y) % 2 == 0) 
                ? Color{100, 180, 100, 255}   // Vert clair
                : Color{80, 150, 80, 255};    // Vert foncé
            
            DrawIsometricTile(tileCenter, 64.0f, 32.0f, tileColor);
        }
    }
    
    EndDrawing();
}

}