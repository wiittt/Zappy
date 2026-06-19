/*
** EPITECH PROJECT, 2025
** G-YEP-400-PAR-4-1-zappy-19
** File description:
** Settings.cpp
*/

#include "RaylibRenderer.hpp"

namespace zappy::gui::graphics {

void RaylibRenderer::updateSettingsPositions(float centerX)
{
    float row1Y = SETTINGS_ROW_START_Y;
    float row2Y = SETTINGS_ROW_START_Y + SETTINGS_ROW_GAP;
    float row3Y = SETTINGS_ROW_START_Y + (SETTINGS_ROW_GAP * 2.0f);

    res1080Btn_.setPosition(centerX - BTN_WIDTH - SETTINGS_COL_GAP, row1Y);
    res720Btn_.setPosition(centerX + SETTINGS_COL_GAP, row1Y);
    
    fullscreenBtn_.setPosition(centerX - (BTN_WIDTH / 2.0f), row2Y);
    
    fps60Btn_.setPosition(centerX - BTN_WIDTH - SETTINGS_COL_GAP, row3Y);
    fps120Btn_.setPosition(centerX + SETTINGS_COL_GAP, row3Y);
}

void RaylibRenderer::drawSettingsUI(float centerX)
{
    DrawText(UI_SETTINGS_TITLE, centerX - MeasureText(UI_SETTINGS_TITLE, UI_SETTINGS_FONT_SIZE) / 2.0f, UI_SETTINGS_Y, UI_SETTINGS_FONT_SIZE, RAYWHITE);
    
    res1080Btn_.draw();
    res720Btn_.draw();
    fullscreenBtn_.draw();
    fps60Btn_.draw();
    fps120Btn_.draw();
    backBtn_.draw();
}

void RaylibRenderer::handleSettingsClicks(data::GameState& gameState)
{
    if (res1080Btn_.isClicked()) {
        gameState.settings.windowWidth = 1920;
        gameState.settings.windowHeight = 1080;
        SetWindowSize(1920, 1080);
        return;
    }
    if (res720Btn_.isClicked()) {
        gameState.settings.windowWidth = 1280;
        gameState.settings.windowHeight = 720;
        SetWindowSize(1280, 720);
        return;
    }
    if (fullscreenBtn_.isClicked()) {
        gameState.settings.isFullscreen = !gameState.settings.isFullscreen;
        ToggleFullscreen();
        return;
    }
    if (fps60Btn_.isClicked()) {
        gameState.settings.targetFps = 60;
        SetTargetFPS(60);
        return;
    }
    if (fps120Btn_.isClicked()) {
        gameState.settings.targetFps = 120;
        SetTargetFPS(120);
        return;
    }
    if (backBtn_.isClicked()) {
        gameState.currentScreen = data::AppScreen::MENU;
        return;
    }
}

void RaylibRenderer::drawSettings(data::GameState& gameState)
{
    float screenW = static_cast<float>(GetScreenWidth());
    float centerX = screenW / 2.0f;

    updateSettingsPositions(centerX);
    drawSettingsUI(centerX);
    handleSettingsClicks(gameState);
}

}
