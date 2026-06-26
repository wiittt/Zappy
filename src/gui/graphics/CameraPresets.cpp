/*
** EPITECH PROJECT, 2025
** G-YEP-400-PAR-4-1-zappy-19
** File description:
** CameraPresets.cpp
*/

#include "RaylibRenderer.hpp"

namespace zappy::gui::graphics {


void RaylibRenderer::updateCustomCamera(const data::GameState& gameState)
{
    if (!IsCursorHidden())
        return;

    Vector3 movement = {0.0f, 0.0f, 0.0f};
    float speed = GetFrameTime() * 15.0f;

    // AZERTY && QWERTY
    if (IsKeyDown(KEY_W) || IsKeyDown(KEY_Z))
        movement.x += speed;
    if (IsKeyDown(KEY_S))
        movement.x -= speed;
    if (IsKeyDown(KEY_D))
        movement.y += speed;
    if (IsKeyDown(KEY_A) || IsKeyDown(KEY_Q))
        movement.y -= speed;

    if (IsKeyDown(KEY_SPACE))
        movement.z += speed;
    if (IsKeyDown(KEY_LEFT_SHIFT))
        movement.z -= speed;

    Vector3 rotation = {0.0f, 0.0f, 0.0f};
    Vector2 mouseDelta = GetMouseDelta();
    rotation.x = mouseDelta.x * gameState.settings.cameraSensitivity;
    rotation.y = mouseDelta.y * gameState.settings.cameraSensitivity;
    rotation.z = 0.0f;

    UpdateCameraPro(&camera_, movement, rotation, GetMouseWheelMove() * 2.0f);
}

void RaylibRenderer::applyCameraPreset(int preset, const data::GameState& gameState)
{
    float centerX = gameState.mapWidth / 2.0f;
    float centerY = gameState.mapHeight / 2.0f;

    switch (preset) {
        case 1: camera_.position = { centerX + 10.0f, 15.0f, centerY + 10.0f }; break;  // Isométrique
        case 2: camera_.position = { centerX, 5.0f, centerY + 15.0f }; break;           // Frontale
        case 3: camera_.position = { centerX + 15.0f, 5.0f, centerY }; break;           // Latérale
        case 4: camera_.position = { centerX, 30.0f, centerY + 30.0f }; break;          // Vue globale
    }
    camera_.target = { centerX, 0.0f, centerY };
}

}