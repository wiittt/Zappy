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
    SetTargetFPS(TARGET_FPS);

    camera_.position = Vector3{ CAMERA_INIT_POS_X, CAMERA_INIT_POS_Y, CAMERA_INIT_POS_Z };
    camera_.target = Vector3{ CAMERA_INIT_TARGET_X, CAMERA_INIT_TARGET_Y, CAMERA_INIT_TARGET_Z };
    camera_.up = Vector3{ CAMERA_UP_X, CAMERA_UP_Y, CAMERA_UP_Z };
    camera_.fovy = CAMERA_FOVY;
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

    if (inv.food > 0) {
        DrawSphere(Vector3{posX + FOOD_OFFSET_X, RESOURCE_ELEVATION, posZ + FOOD_OFFSET_Z}, RESOURCE_RADIUS, RED);
    }
    if (inv.linemate > 0) {
        DrawSphere(Vector3{posX + LINEMATE_OFFSET_X, RESOURCE_ELEVATION, posZ + LINEMATE_OFFSET_Z}, RESOURCE_RADIUS, BLUE);
    }
    if (inv.sibur > 0) {
        DrawSphere(Vector3{posX + SIBUR_OFFSET_X, RESOURCE_ELEVATION, posZ + SIBUR_OFFSET_Z}, RESOURCE_RADIUS, GREEN);
    }
}

void RaylibRenderer::drawPlayers(const data::GameState& gameState)
{
    for (const auto& [id, player] : gameState.players) {
        float posX = static_cast<float>(player.x);
        float posZ = static_cast<float>(player.y);
        
        DrawCylinder(Vector3{posX, PLAYER_ELEVATION, posZ}, PLAYER_RADIUS, PLAYER_RADIUS, PLAYER_HEIGHT, PLAYER_SLICES, PURPLE);
        DrawCylinderWires(Vector3{posX, PLAYER_ELEVATION, posZ}, PLAYER_RADIUS, PLAYER_RADIUS, PLAYER_HEIGHT, PLAYER_SLICES, BLACK);

        float dirX = 0.0f;
        float dirZ = 0.0f;
        switch (player.orientation) {
            case 1: dirZ = -1.0f; break; // North
            case 2: dirX = 1.0f; break;  // East
            case 3: dirZ = 1.0f; break;  // South
            case 4: dirX = -1.0f; break; // West
        }
        Vector3 coneStart = { posX, PLAYER_ELEVATION, posZ };
        Vector3 coneEnd = { posX + (dirX * VISION_CONE_LENGTH), PLAYER_ELEVATION, posZ + (dirZ * VISION_CONE_LENGTH) };
        
        DrawCylinderEx(coneStart, coneEnd, VISION_CONE_START_RADIUS, VISION_CONE_END_RADIUS, PLAYER_SLICES, VISION_CONE_COLOR);
    }
}

void RaylibRenderer::drawMap(const data::GameState& gameState)
{
    for (int y = 0; y < gameState.mapHeight; ++y) {
        for (int x = 0; x < gameState.mapWidth; ++x) {
            Vector3 pos = { static_cast<float>(x), 0.0f, static_cast<float>(y) };
            
            Color tileColor = ((x + y) % 2 == 0) ? TILE_COLOR_EVEN : TILE_COLOR_ODD;
            
            DrawCube(pos, TILE_SIZE, TILE_SIZE, TILE_SIZE, tileColor);
            DrawCubeWires(pos, TILE_SIZE, TILE_SIZE, TILE_SIZE, DARKGRAY);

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
    ClearBackground(BG_COLOR);
    BeginMode3D(camera_);
    DrawGrid(GRID_SLICES, GRID_SPACING);

    if (gameState.mapWidth > 0 && gameState.mapHeight > 0) {
        drawMap(gameState);
        drawPlayers(gameState);
    }

    EndMode3D();
    DrawFPS(UI_FPS_X, UI_FPS_Y);
    DrawText(UI_TITLE_TEXT, UI_TITLE_X, UI_TITLE_Y, UI_TITLE_FONT_SIZE, LIGHTGRAY);
    EndDrawing();
}

}
