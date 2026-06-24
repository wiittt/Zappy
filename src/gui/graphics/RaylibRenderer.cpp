/*
** EPITECH PROJECT, 2025
** G-YEP-400-PAR-4-1-zappy-19
** File description:
** RaylibRenderer.cpp
*/

#include "RaylibRenderer.hpp"
#include <raylib.h>
#include <algorithm>

namespace zappy::gui::graphics {

RaylibRenderer::RaylibRenderer() = default;

RaylibRenderer::~RaylibRenderer()
{
    close();
}

void RaylibRenderer::init(int width, int height, const std::string& title)
{
    InitWindow(width, height, title.c_str());
    SetExitKey(KEY_NULL);
    SetTargetFPS(TARGET_FPS);

    camera_.position = Vector3{ CAMERA_INIT_POS_X, CAMERA_INIT_POS_Y, CAMERA_INIT_POS_Z };
    camera_.target = Vector3{ CAMERA_INIT_TARGET_X, CAMERA_INIT_TARGET_Y, CAMERA_INIT_TARGET_Z };
    camera_.up = Vector3{ CAMERA_UP_X, CAMERA_UP_Y, CAMERA_UP_Z };
    camera_.fovy = CAMERA_FOVY;
    camera_.projection = CAMERA_PERSPECTIVE;
    EnableCursor();
}

void RaylibRenderer::close()
{
    if (IsWindowReady())
        CloseWindow();
}

bool RaylibRenderer::shouldClose() const
{
    return WindowShouldClose();
}

void RaylibRenderer::drawWinScreen(data::GameState& gameState)
{
    float screenW = static_cast<float>(GetScreenWidth());
    float screenH = static_cast<float>(GetScreenHeight());
    float centerX = screenW / 2.0f;
    float centerY = screenH / 2.0f;

    std::string winText = gameState.winningTeam + " WINS !";
    int textWidth = MeasureText(winText.c_str(), 60);
    DrawText(winText.c_str(), centerX - (textWidth / 2.0f), centerY - 100.0f, 60, GOLD);

    winMenuBtn_.setPosition(centerX - (BTN_WIDTH / 2.0f), centerY + 50.0f);
    winMenuBtn_.draw();

    if (winMenuBtn_.isClicked()) {
        gameState.winningTeam = "";
        gameState.currentScreen = data::AppScreen::MENU;
        return;
    }
}

void RaylibRenderer::drawEggs(const data::GameState& gameState)
{
    for (const auto& [id, egg] : gameState.eggs) {
        Vector3 pos = { static_cast<float>(egg.x) + 0.35f, 0.65f, static_cast<float>(egg.y) + 0.35f };
        
        DrawSphere(pos, 0.15f, RAYWHITE);
        DrawSphereWires(pos, 0.15f, 8, 8, LIGHTGRAY);
    }
}

void RaylibRenderer::drawEventLog(const data::GameState& gameState)
{
    int totalMsgs = static_cast<int>(gameState.serverMessages.size());
    int startIdx = (totalMsgs > 5) ? totalMsgs - 5 : 0;
    
    float startY = static_cast<float>(GetScreenHeight()) - 150.0f;
    DrawText("EVENT LOG", 20, startY - 30, 20, GRAY);
    
    for (int i = startIdx; i < totalMsgs; ++i) {
        DrawText(gameState.serverMessages[i].c_str(), 20, startY, 16, LIGHTGRAY);
        startY += 20.0f;
    }
}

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

void RaylibRenderer::drawMenu(data::GameState& gameState)
{
    float screenW = static_cast<float>(GetScreenWidth());
    float screenH = static_cast<float>(GetScreenHeight());
    float centerX = screenW / 2.0f;
    float centerY = screenH / 2.0f;

    // update button positions
    float btnStartX = centerX - (BTN_WIDTH / 2.0f);
    playBtn_.setPosition(btnStartX, centerY - BTN_HEIGHT - BTN_SPACING);
    settingsBtn_.setPosition(btnStartX, centerY);
    quitBtn_.setPosition(btnStartX, centerY + BTN_HEIGHT + BTN_SPACING);

    // Draw Title
    float titleY = centerY - 200.0f;
    DrawText(UI_TITLE_TEXT, centerX - MeasureText(UI_TITLE_TEXT, 60) / 2.0f, titleY, 60, RAYWHITE);
    
    // Draw Buttons
    playBtn_.draw();
    settingsBtn_.draw();
    quitBtn_.draw();

    // Handle Clicks
    if (playBtn_.isClicked()) {
        gameState.currentScreen = data::AppScreen::GAME;
        DisableCursor();
        return;
    }
    if (settingsBtn_.isClicked()) {
        gameState.currentScreen = data::AppScreen::SETTINGS;
        return;
    }
    if (quitBtn_.isClicked()) {
        gameState.isRunning = false;
        return;
    }
}

void RaylibRenderer::drawGame(data::GameState& gameState)
{
    if (!gameState.winningTeam.empty()) {
        gameState.currentScreen = data::AppScreen::WIN_SCREEN;
        EnableCursor();
        return;
    }
    if (IsKeyPressed(KEY_ESCAPE)) {
        gameState.currentScreen = data::AppScreen::MENU;
        EnableCursor();
    }
    if (IsKeyPressed(KEY_UP)) {
        gameState.newTime = std::min(gameState.timeUnit + 10, 1000);
        gameState.pendingTimeUpdate = true;
    }
    if (IsKeyPressed(KEY_DOWN)) {
        gameState.newTime = std::max(gameState.timeUnit - 10, 1);
        gameState.pendingTimeUpdate = true;
    }
    if (IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)) {
        if (IsCursorHidden()) EnableCursor();
        else DisableCursor();
    }
    handleRaycast(gameState);
    if (IsCursorHidden()) {
        UpdateCamera(&camera_, CAMERA_FREE);
    }
    BeginMode3D(camera_);
    DrawGrid(GRID_SLICES, GRID_SPACING);

    if (gameState.mapWidth > 0 && gameState.mapHeight > 0) {
        drawMap(gameState);
        drawEggs(gameState);
        drawPlayers(gameState);
        drawIncantations(gameState);
    }
    EndMode3D();
    drawFloatingLevels(gameState);
    drawHUD(gameState);
    drawEventLog(gameState);
    DrawFPS(UI_FPS_X, UI_FPS_Y);
}

void RaylibRenderer::draw(data::GameState& gameState)
{
    if (gameState.settings.pendingResolutionChange) {
        SetWindowSize(gameState.settings.windowWidth, gameState.settings.windowHeight);
        if (gameState.settings.isFullscreen != IsWindowFullscreen())
            ToggleFullscreen();
        SetTargetFPS(gameState.settings.targetFps);
        gameState.settings.pendingResolutionChange = false;
    }
    BeginDrawing();
    ClearBackground(BG_COLOR);

    switch (gameState.currentScreen) {
        case data::AppScreen::MENU:
            drawMenu(gameState);
            break;
        case data::AppScreen::SETTINGS:
            drawSettings(gameState);
            break;
        case data::AppScreen::GAME:
            drawGame(gameState);
            break;
        case data::AppScreen::WIN_SCREEN:
            drawWinScreen(gameState);
            break;
    }
    EndDrawing();
}

}
