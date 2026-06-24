/*
** EPITECH PROJECT, 2025
** G-YEP-400-PAR-4-1-zappy-19
** File description:
** PlayerAnimations.cpp
*/

#include "RaylibRenderer.hpp"
#include <raymath.h>
#include <algorithm>

namespace zappy::gui::graphics {

static Vector3 getDirectionFromOrientation(int orientation)
{
    if (orientation >= 0 && orientation <= 3) {
        orientation += 1; 
    }
    switch (orientation) {
        case 1: return { 0.0f, 0.0f, -1.0f}; // North
        case 2: return { 1.0f, 0.0f,  0.0f}; // East
        case 3: return { 0.0f, 0.0f,  1.0f}; // South
        case 4: return {-1.0f, 0.0f,  0.0f}; // West
        default: return {0.0f, 0.0f, -1.0f};
    }
}

void RaylibRenderer::syncVisualPlayers(const data::GameState& gameState)
{
    for (const auto& [id, player] : gameState.players) {
        Vector3 logicalPos = {static_cast<float>(player.x), PLAYER_ELEVATION, static_cast<float>(player.y)};
        Vector3 logicalDir = getDirectionFromOrientation(player.orientation);

        if (visualPlayers_.find(id) == visualPlayers_.end()) {
            VisualPlayer vp{logicalPos, logicalPos, logicalDir, logicalDir, 0.0f, false};
            visualPlayers_[id] = vp;
        } else {
            visualPlayers_[id].targetPos = logicalPos;
            visualPlayers_[id].targetDir = logicalDir;
            if (Vector3Distance(visualPlayers_[id].pos, logicalPos) > 2.0f)
                visualPlayers_[id].pos = logicalPos;
        }
    }
}

void RaylibRenderer::markDyingPlayers(const data::GameState& gameState)
{
    for (auto& [id, vp] : visualPlayers_) {
        if (gameState.players.find(id) == gameState.players.end())
            vp.isDying = true;
    }
}

void RaylibRenderer::animateVisualPlayers(float dt)
{
    for (auto it = visualPlayers_.begin(); it != visualPlayers_.end();) {
        auto& vp = it->second;
        if (vp.isDying) {
            vp.scale -= dt * ANIM_SPEED;
            if (vp.scale <= 0.0f) {
                it = visualPlayers_.erase(it);
                continue;
            }
        } else if (vp.scale < 1.0f) {
            vp.scale = std::min(vp.scale + dt * ANIM_SPEED, 1.0f);
        }
        vp.pos = Vector3Lerp(vp.pos, vp.targetPos, dt * ANIM_SPEED);
        vp.dir = Vector3Lerp(vp.dir, vp.targetDir, dt * ANIM_SPEED);
        ++it;
    }
}

void RaylibRenderer::updatePlayerAnimations(const data::GameState& gameState)
{
    syncVisualPlayers(gameState);
    markDyingPlayers(gameState);
    animateVisualPlayers(GetFrameTime());
}

void RaylibRenderer::drawPlayers(const data::GameState& gameState)
{
    updatePlayerAnimations(gameState);
    for (const auto& [id, vp] : visualPlayers_) {
        
        float scaledRadius = PLAYER_RADIUS * vp.scale;
        float scaledHeight = PLAYER_HEIGHT * vp.scale;
        Vector3 renderPos = {vp.pos.x, PLAYER_ELEVATION * vp.scale, vp.pos.z};

        // Body
        DrawCylinder(renderPos, scaledRadius, scaledRadius, scaledHeight, PLAYER_SLICES, PURPLE);
        DrawCylinderWires(renderPos, scaledRadius, scaledRadius, scaledHeight, PLAYER_SLICES, BLACK);

        // vision cone
        Vector3 coneStart = renderPos;
        Vector3 normDir = Vector3Normalize(vp.dir);
        Vector3 coneEnd = {
            renderPos.x + (normDir.x * VISION_CONE_LENGTH * vp.scale),
            renderPos.y,
            renderPos.z + (normDir.z * VISION_CONE_LENGTH * vp.scale)
        };
        DrawCylinderEx(coneStart, coneEnd, VISION_CONE_START_RADIUS, VISION_CONE_END_RADIUS * vp.scale, PLAYER_SLICES, VISION_CONE_COLOR);
    }
}

void RaylibRenderer::drawIncantations(const data::GameState& gameState)
{
    for (const auto& [id, player] : gameState.players) {
        if (player.isIncanting) {
            Vector3 pos = { static_cast<float>(player.x), 2.0f, static_cast<float>(player.y) };
            DrawCylinder(pos, 0.4f, 0.4f, 4.0f, 16, {0, 121, 241, 120});
            DrawCylinderWires(pos, 0.4f, 0.4f, 4.0f, 16, BLUE);
        }
    }
}

}
