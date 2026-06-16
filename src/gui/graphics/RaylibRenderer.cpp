/*
** EPITECH PROJECT, 2025
** G-YEP-400-PAR-4-1-zappy-19
** File description:
** RaylibRenderer.cpp
*/

#include "RaylibRenderer.hpp"

namespace zappy::gui::graphics {

RaylibRenderer::RaylibRenderer() = default;

RaylibRenderer::~RaylibRenderer() { close(); }

void RaylibRenderer::init(int width, int height, const std::string& title)
{
    InitWindow(width, height, title.c_str());
    SetTargetFPS(120);

    camera_.position = Vector3{ 10.0f, 15.0f, 10.0f };
    camera_.target = Vector3{ 0.0f, 0.0f, 0.0f };
    camera_.up = Vector3{ 0.0f, 1.0f, 0.0f };
    camera_.fovy = 45.0f;
    camera_.projection = CAMERA_PERSPECTIVE;
    DisableCursor();
}

void RaylibRenderer::close()
{
    if (IsWindowReady()) CloseWindow();
}

bool RaylibRenderer::shouldClose() const { return WindowShouldClose(); }

void RaylibRenderer::drawResources(int x, int y, const data::Inventory& inv)
{
    float posX = static_cast<float>(x);
    float posZ = static_cast<float>(y);

    if (inv.food > 0)     DrawSphere(Vector3{posX - 0.2f, 0.6f, posZ - 0.2f}, 0.1f, RED);
    if (inv.linemate > 0) DrawSphere(Vector3{posX + 0.2f, 0.6f, posZ - 0.2f}, 0.1f, BLUE);
    if (inv.sibur > 0)    DrawSphere(Vector3{posX - 0.2f, 0.6f, posZ + 0.2f}, 0.1f, GREEN);
}

void RaylibRenderer::drawPlayers(const data::GameState& gameState)
{
    for (const auto& [id, player] : gameState.players) {
        float posX = static_cast<float>(player.x);
        float posZ = static_cast<float>(player.y);
        
        DrawCylinder(Vector3{posX, 1.0f, posZ}, 0.3f, 0.3f, 1.0f, 16, PURPLE);
        DrawCylinderWires(Vector3{posX, 1.0f, posZ}, 0.3f, 0.3f, 1.0f, 16, BLACK);
    }
}

void RaylibRenderer::drawMap(const data::GameState& gameState)
{
    for (int y = 0; y < gameState.mapHeight; ++y) {
        for (int x = 0; x < gameState.mapWidth; ++x) {
            Vector3 pos = { static_cast<float>(x), 0.0f, static_cast<float>(y) };
            
            Color tileColor = ((x + y) % 2 == 0) ? Color{100, 180, 100, 255} : Color{80, 150, 80, 255};
            
            DrawCube(pos, 1.0f, 1.0f, 1.0f, tileColor);
            DrawCubeWires(pos, 1.0f, 1.0f, 1.0f, DARKGRAY);

            if (!gameState.map.empty()) {
                int index = y * gameState.mapWidth + x;
                drawResources(x, y, gameState.map[index].resources);
            }
        }
    }
}

void RaylibRenderer::draw(const data::GameState& gameState)
{
    if (IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)) {
        if (IsCursorHidden()) {
            EnableCursor();
        } else {
            DisableCursor();
        }
    }
    if (IsCursorHidden()) {
        UpdateCamera(&camera_, CAMERA_FREE);
    }

    BeginDrawing();
    ClearBackground(Color{30, 30, 40, 255});
    BeginMode3D(camera_);
    DrawGrid(20, 1.0f);

    if (gameState.mapWidth > 0 && gameState.mapHeight > 0) {
        drawMap(gameState);
        drawPlayers(gameState);
    }

    EndMode3D();
    DrawFPS(10, 10);
    DrawText("Zappy 3D", 10, 40, 20, LIGHTGRAY);
    EndDrawing();
}

}
