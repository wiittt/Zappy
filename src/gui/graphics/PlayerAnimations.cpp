/*
** EPITECH PROJECT, 2025
** G-YEP-400-PAR-4-1-zappy-19
** File description:
** PlayerAnimations.cpp
*/

#include "RaylibRenderer.hpp"
#include <raymath.h>
#include <rlgl.h>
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

void RaylibRenderer::syncVisualPlayers(data::GameState& gameState)
{
    for (auto& [id, player] : gameState.players) {
        Vector3 logicalPos = {static_cast<float>(player.x), PLAYER_ELEVATION, static_cast<float>(player.y)};
        Vector3 logicalDir = getDirectionFromOrientation(player.orientation);

        if (visualPlayers_.find(id) == visualPlayers_.end()) {
            VisualPlayer vp{logicalPos, logicalPos, logicalDir, logicalDir, 0.0f, false, false, 0.0f};
            visualPlayers_[id] = vp;
        } else {
            visualPlayers_[id].targetPos = logicalPos;
            visualPlayers_[id].targetDir = logicalDir;
            if (Vector3Distance(visualPlayers_[id].pos, logicalPos) > 2.0f)
                visualPlayers_[id].pos = logicalPos;
        }
        if (player.isKicked && Vector3Distance(visualPlayers_[id].pos, logicalPos) > 0.1f) {
            visualPlayers_[id].isKicked = true;
            player.isKicked = false;
        }
    }
}

void RaylibRenderer::markDyingPlayers(data::GameState& gameState)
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
        // kick animation
        if (vp.isKicked) {
            vp.spinAngle += dt * 1500.0f;
            if (Vector3Distance(vp.pos, vp.targetPos) < 0.05f) {
                vp.isKicked = false;
                vp.spinAngle = 0.0f;
            }
        } else {
            vp.spinAngle = 0.0f;
        }
        ++it;
    }
}

void RaylibRenderer::updatePlayerAnimations(data::GameState& gameState)
{
    syncVisualPlayers(gameState);
    markDyingPlayers(gameState);
    animateVisualPlayers(GetFrameTime());
}

void RaylibRenderer::drawPlayers(data::GameState& gameState)
{
    updatePlayerAnimations(gameState);
    static constexpr Color TEAM_COLORS[] = { RED, BLUE, GOLD, MAGENTA, ORANGE, PINK, LIME, SKYBLUE };
    static constexpr int TEAM_COLOR_COUNT = sizeof(TEAM_COLORS) / sizeof(TEAM_COLORS[0]);

    for (const auto& [id, vp] : visualPlayers_) {
        auto it = gameState.players.find(id);
        std::string teamName = (it != gameState.players.end()) ? it->second.teamName : "Unknown";
        int colorIndex = static_cast<int>(std::hash<std::string>{}(teamName)) % TEAM_COLOR_COUNT;
        Color tint = TEAM_COLORS[std::abs(colorIndex)];

        float angle = atan2(vp.dir.x, vp.dir.z) * RAD2DEG;
        angle += vp.spinAngle;

        float s = vp.scale;
        Vector3 pos = {vp.pos.x * TILE_SPACING, 0.5f, vp.pos.z * TILE_SPACING};
        DrawModelEx(assetManager_.getPlayer(), pos,
            Vector3{0.0f, 1.0f, 0.0f}, angle, Vector3{0.6f * s, 0.6f * s, 0.6f * s}, WHITE);
        Color highlight = {tint.r, tint.g, tint.b, 80};
        DrawModelEx(assetManager_.getPlayer(), pos,
            Vector3{0.0f, 1.0f, 0.0f}, angle, Vector3{0.68f * s, 0.68f * s, 0.68f * s}, highlight);
    }
}

void RaylibRenderer::drawIncantations(const data::GameState& gameState)
{
    for (const auto& [id, player] : gameState.players) {
        if (!player.isIncanting) continue;
        float pulse = 0.8f + 0.2f * sinf(static_cast<float>(GetTime()) * 8.0f);
        rlSetBlendMode(BLEND_ADDITIVE);
        DrawCylinder(
            Vector3{static_cast<float>(player.x) * TILE_SPACING, 0.0f, static_cast<float>(player.y) * TILE_SPACING},
            pulse * 0.45f, pulse * 0.45f, 15.0f, 16,
            Color{200, 100, 255, 120});
        rlSetBlendMode(BLEND_ALPHA);
    }
}

}
