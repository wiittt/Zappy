/*
** EPITECH PROJECT, 2025
** G-YEP-400-PAR-4-1-zappy-19
** File description:
** RaylibRenderer.cpp
*/

#include "RaylibRenderer.hpp"
#include <raylib.h>
#include <rlgl.h>
#include <cmath>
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
    InitAudioDevice();
    assetManager_.load();
    SetExitKey(KEY_NULL);
    SetTargetFPS(TARGET_FPS);
    PlayMusicStream(assetManager_.getBgm());

    camera_.position = Vector3{ CAMERA_INIT_POS_X, CAMERA_INIT_POS_Y, CAMERA_INIT_POS_Z };
    camera_.target = Vector3{ CAMERA_INIT_TARGET_X, CAMERA_INIT_TARGET_Y, CAMERA_INIT_TARGET_Z };
    camera_.up = Vector3{ CAMERA_UP_X, CAMERA_UP_Y, CAMERA_UP_Z };
    camera_.fovy = CAMERA_FOVY;
    camera_.projection = CAMERA_PERSPECTIVE;
    EnableCursor();
    stars_.reserve(300);
    for (int i = 0; i < 300; ++i)
        stars_.push_back(Vector3{
            static_cast<float>(GetRandomValue(-100, 100)),
            static_cast<float>(GetRandomValue(-10, 80)),
            static_cast<float>(GetRandomValue(-100, 100))
        });
}

void RaylibRenderer::close()
{
    if (IsWindowReady()) {
        assetManager_.unload();
        CloseAudioDevice();
        CloseWindow();
    }
}

bool RaylibRenderer::shouldClose() const
{
    return WindowShouldClose();
}

void RaylibRenderer::playPendingSounds(data::GameState& gameState)
{
    UpdateMusicStream(assetManager_.getBgm());

    for (auto soundType : gameState.pendingSounds) {
        switch (soundType) {
            case data::SoundType::BROADCAST: PlaySound(assetManager_.getBroadcastSfx()); break;
            case data::SoundType::INCANTATION: PlaySound(assetManager_.getIncantationSfx()); break;
            case data::SoundType::DEATH: PlaySound(assetManager_.getDeathSfx()); break;
            case data::SoundType::WIN: PlaySound(assetManager_.getWinSfx()); break;
        }
    }
    gameState.pendingSounds.clear();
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
        Vector3 pos = { static_cast<float>(egg.x) + 0.35f, 0.8f, static_cast<float>(egg.y) + 0.35f };
        DrawBillboard(camera_, assetManager_.getEggTexture(), pos, 0.5f, WHITE);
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

void RaylibRenderer::drawResources(float x, float y, const data::Inventory& inv)
{
    float posX = x;
    float posZ = y;
    float timeOffset = x + y;
    float billboardY = 0.8f + 0.1f * sinf(static_cast<float>(GetTime()) * 3.0f + timeOffset);
    const float BILLBOARD_SIZE = 0.4f;
    const auto& textures = assetManager_.getResourceTextures();

    if (inv.food > 0)
        DrawBillboard(camera_, textures[0], {posX + FOOD_OFFSET_X, billboardY, posZ + FOOD_OFFSET_Z}, BILLBOARD_SIZE, WHITE);
    if (inv.linemate > 0)
        DrawBillboard(camera_, textures[1], {posX + LINEMATE_OFFSET_X, billboardY, posZ + LINEMATE_OFFSET_Z}, BILLBOARD_SIZE, WHITE);
    if (inv.deraumere > 0)
        DrawBillboard(camera_, textures[2], {posX + DERAUMERE_OFFSET_X, billboardY, posZ + DERAUMERE_OFFSET_Z}, BILLBOARD_SIZE, WHITE);
    if (inv.sibur > 0)
        DrawBillboard(camera_, textures[3], {posX + SIBUR_OFFSET_X, billboardY, posZ + SIBUR_OFFSET_Z}, BILLBOARD_SIZE, WHITE);
    if (inv.mendiane > 0)
        DrawBillboard(camera_, textures[4], {posX + MENDIANE_OFFSET_X, billboardY, posZ + MENDIANE_OFFSET_Z}, BILLBOARD_SIZE, WHITE);
    if (inv.phiras > 0)
        DrawBillboard(camera_, textures[5], {posX + PHIRAS_OFFSET_X, billboardY, posZ + PHIRAS_OFFSET_Z}, BILLBOARD_SIZE, WHITE);
    if (inv.thystame > 0)
        DrawBillboard(camera_, textures[6], {posX + THYSTAME_OFFSET_X, billboardY, posZ + THYSTAME_OFFSET_Z}, BILLBOARD_SIZE, WHITE);
}

void RaylibRenderer::drawFOV(const data::GameState& gameState)
{
    if (!gameState.showFOV)
        return;
    static constexpr Color TEAM_COLORS[] = { RED, BLUE, GOLD, MAGENTA, ORANGE, PINK, LIME, SKYBLUE };
    static constexpr int TEAM_COLOR_COUNT = sizeof(TEAM_COLORS) / sizeof(TEAM_COLORS[0]);

    for (const auto& [id, player] : gameState.players) {
        int ci = std::abs(static_cast<int>(std::hash<std::string>{}(player.teamName)) % TEAM_COLOR_COUNT);
        Color teamColor = TEAM_COLORS[ci];

        for (int row = 0; row <= player.level; ++row) {
            for (int col = -row; col <= row; ++col) {
                int dx = 0;
                int dy = 0;
                int visualDir = (player.orientation % 4) + 1;
                
                if (visualDir == 1)
                    { dx = col;  dy = -row; }
                else if (visualDir == 2)
                    { dx = row;  dy = col;  }
                else if (visualDir == 3)
                    { dx = -col; dy = row;  }
                else
                    { dx = -row; dy = -col; }

                int mapX = (player.x + dx) % gameState.mapWidth;
                if (mapX < 0)
                    mapX += gameState.mapWidth;
                int mapY = (player.y + dy) % gameState.mapHeight;
                if (mapY < 0)
                    mapY += gameState.mapHeight;

                DrawCube(Vector3{static_cast<float>(mapX) * TILE_SPACING, 0.52f, static_cast<float>(mapY) * TILE_SPACING},
                    1.0f, 0.01f, 1.0f, Fade(teamColor, 0.3f));
            }
        }
    }
}

void RaylibRenderer::drawMap(const data::GameState& gameState)
{
    for (int y = 0; y < gameState.mapHeight; ++y) {
        for (int x = 0; x < gameState.mapWidth; ++x) {
            float px = x * TILE_SPACING;
            float pz = y * TILE_SPACING;
            Vector3 pos = { px, -0.5f, pz };
            DrawModel(assetManager_.getMapTile(), pos, 1.0f, Color{100, 200, 100, 255});
            if (!gameState.map.empty()) {
                int index = y * gameState.mapWidth + x;
                drawResources(px, pz, gameState.map[index].resources);
            }
        }
    }
    float startOffset = -(TILE_SPACING / 2.0f);
    float maxX = static_cast<float>(gameState.mapWidth) * TILE_SPACING + startOffset;
    float maxZ = static_cast<float>(gameState.mapHeight) * TILE_SPACING + startOffset;

    for (int i = 0; i <= gameState.mapWidth; ++i) {
        float x = static_cast<float>(i) * TILE_SPACING + startOffset;
        DrawLine3D(Vector3{x, 0.51f, startOffset}, Vector3{x, 0.51f, maxZ}, Color{0, 0, 0, 180});
    }
    for (int i = 0; i <= gameState.mapHeight; ++i) {
        float z = static_cast<float>(i) * TILE_SPACING + startOffset;
        DrawLine3D(Vector3{startOffset, 0.51f, z}, Vector3{maxX, 0.51f, z}, Color{0, 0, 0, 180});
    }
}

void RaylibRenderer::updateMenuLayout(float centerX, float centerY)
{
    float btnStartX = centerX - (BTN_WIDTH / 2.0f);
    playBtn_.setPosition(btnStartX, centerY - BTN_HEIGHT - BTN_SPACING);
    settingsBtn_.setPosition(btnStartX, centerY);
    quitBtn_.setPosition(btnStartX, centerY + BTN_HEIGHT + BTN_SPACING);
}

void RaylibRenderer::handleMenuClicks(data::GameState& gameState)
{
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

void RaylibRenderer::drawMenu(data::GameState& gameState)
{
    float centerX = static_cast<float>(GetScreenWidth()) / 2.0f;
    float centerY = static_cast<float>(GetScreenHeight()) / 2.0f;

    updateMenuLayout(centerX, centerY);
    DrawText(UI_TITLE_TEXT, centerX - MeasureText(UI_TITLE_TEXT, 60) / 2.0f, centerY - 200.0f, 60, RAYWHITE);
    playBtn_.draw();
    settingsBtn_.draw();
    quitBtn_.draw();
    handleMenuClicks(gameState);
}

void RaylibRenderer::handleGameInput(data::GameState& gameState)
{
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
        if (IsCursorHidden())
            EnableCursor();
        else
            DisableCursor();
    }
    if (IsKeyPressed(KEY_U))
        gameState.showFOV = !gameState.showFOV;
    if (IsKeyPressed(KEY_ONE))
        applyCameraPreset(1, gameState);
    if (IsKeyPressed(KEY_TWO))
        applyCameraPreset(2, gameState);
    if (IsKeyPressed(KEY_THREE))
        applyCameraPreset(3, gameState);
    if (IsKeyPressed(KEY_FOUR))
        applyCameraPreset(4, gameState);
}

void RaylibRenderer::drawSky()
{
    for (const auto& star : stars_)
        DrawCube(star, 0.1f, 0.1f, 0.1f, WHITE);
}

void RaylibRenderer::drawBroadcasts(data::GameState& gameState)
{
    for (auto& event : gameState.broadcasts) {
        auto it = gameState.players.find(event.playerId);
        if (it != gameState.players.end()) {
            const auto& player = it->second;
            float px = static_cast<float>(player.x) * TILE_SPACING;
            float pz = static_cast<float>(player.y) * TILE_SPACING;
            float radius = event.lifetime * 8.0f;
            unsigned char alpha = static_cast<unsigned char>(255.0f * (1.0f - (event.lifetime / 1.5f)));

            rlSetBlendMode(BLEND_ADDITIVE);
            DrawCylinderWires(Vector3{px, 0.5f, pz}, radius, radius, 0.1f, 16, Color{0, 255, 255, alpha});
            rlSetBlendMode(BLEND_ALPHA);

            Vector2 screenPos = GetWorldToScreen(Vector3{px, 1.5f, pz}, camera_);
            int textW = MeasureText(event.message.c_str(), 16);
            DrawText(event.message.c_str(), static_cast<int>(screenPos.x) - textW / 2,
                static_cast<int>(screenPos.y), 16, Color{0, 255, 255, alpha});
        }
        event.lifetime += GetFrameTime();
    }
    std::erase_if(gameState.broadcasts, [](const data::BroadcastEvent& e) { return e.lifetime > 1.5f; });
}

void RaylibRenderer::draw3DScene(data::GameState& gameState)
{
    BeginMode3D(camera_);
    drawSky();
    if (gameState.mapWidth > 0 && gameState.mapHeight > 0) {
        drawMap(gameState);
        drawFOV(gameState);
        drawEggs(gameState);
        drawPlayers(gameState);
        drawIncantations(gameState);
        drawBroadcasts(gameState);
    }
    EndMode3D();
}

void RaylibRenderer::drawTopHUD(const data::GameState& gameState)
{
    DrawFPS(UI_FPS_X, UI_FPS_Y);
    DrawText(TextFormat("Server Speed: %d sgt", gameState.timeUnit), 
             UI_FPS_X + 120, UI_FPS_Y, 20, LIGHTGRAY);
}

void RaylibRenderer::drawGame(data::GameState& gameState)
{
    if (!gameState.winningTeam.empty()) {
        gameState.currentScreen = data::AppScreen::WIN_SCREEN;
        EnableCursor();
        return;
    }
    handleGameInput(gameState);
    handleRaycast(gameState);
    updateCustomCamera(gameState);
    draw3DScene(gameState);
    drawFloatingLevels(gameState);
    drawHUD(gameState);
    drawEventLog(gameState);
    drawTopHUD(gameState);
}

void RaylibRenderer::draw(data::GameState& gameState)
{
    playPendingSounds(gameState);
    if (gameState.settings.pendingResolutionChange) {
        SetWindowSize(gameState.settings.windowWidth, gameState.settings.windowHeight);
        if (gameState.settings.isFullscreen != IsWindowFullscreen())
            ToggleFullscreen();
        SetTargetFPS(gameState.settings.targetFps);
        gameState.settings.pendingResolutionChange = false;
    }
    BeginDrawing();
    ClearBackground(Color{ 10, 15, 30, 255 });
    DrawRectangleGradientV(0, 0, GetScreenWidth(), GetScreenHeight(),
        Color{ 10, 15, 30, 255 }, Color{ 30, 90, 180, 255 });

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
