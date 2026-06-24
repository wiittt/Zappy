/*
** EPITECH PROJECT, 2025
** G-YEP-400-PAR-4-1-zappy-19
** File description:
** RaycastHUD.cpp
*/

#include "RaylibRenderer.hpp"

namespace zappy::gui::graphics {

void RaylibRenderer::checkPlayerCollisions(Ray ray, float& closestDist, int& selectedPlayerId)
{
    for (const auto& [id, vp] : visualPlayers_) {
        BoundingBox playerBox = {
            {vp.pos.x - PLAYER_RADIUS, 0.0f, vp.pos.z - PLAYER_RADIUS},
            {vp.pos.x + PLAYER_RADIUS, PLAYER_HEIGHT * vp.scale, vp.pos.z + PLAYER_RADIUS}
        };
        RayCollision collision = GetRayCollisionBox(ray, playerBox);
        if (collision.hit && collision.distance < closestDist) {
            closestDist = collision.distance;
            selectedPlayerId = id;
        }
    }
}

void RaylibRenderer::checkTileCollisions(Ray ray, float& closestDist, int& selectedTileX, int& selectedTileY, int mapWidth, int mapHeight)
{
    float halfTile = TILE_SIZE / 2.0f;

    for (int y = 0; y < mapHeight; ++y) {
        for (int x = 0; x < mapWidth; ++x) {
            float fx = static_cast<float>(x);
            float fy = static_cast<float>(y);
            
            BoundingBox tileBox = {
                { fx - halfTile, 0.0f, fy - halfTile },
                { fx + halfTile, TILE_HITBOX_HEIGHT, fy + halfTile }
            };
            RayCollision collision = GetRayCollisionBox(ray, tileBox);
            if (collision.hit && collision.distance < closestDist) {
                closestDist = collision.distance;
                selectedTileX = x;
                selectedTileY = y;
            }
        }
    }
}

void RaylibRenderer::handleRaycast(data::GameState& gameState)
{
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && !IsCursorHidden()) {
        Ray ray = GetScreenToWorldRay(GetMousePosition(), camera_);
        
        gameState.selectedPlayerId = -1;
        gameState.selectedTileX = -1;
        gameState.selectedTileY = -1;

        float closestDist = RAYCAST_MAX_DIST;
        checkPlayerCollisions(ray, closestDist, gameState.selectedPlayerId);
        if (gameState.selectedPlayerId == -1) {
            checkTileCollisions(ray, closestDist, gameState.selectedTileX, gameState.selectedTileY, gameState.mapWidth, gameState.mapHeight);
        }
        if (gameState.selectedPlayerId != -1 && gameState.selectedPlayerId != gameState.lastSelectedPlayerId) {
            gameState.pendingPinRequest = true;
            gameState.pinTargetId = gameState.selectedPlayerId;
            gameState.lastSelectedPlayerId = gameState.selectedPlayerId;
        }
    }
}

void RaylibRenderer::drawFloatingLevels(const data::GameState& gameState)
{
    for (const auto& [id, vp] : visualPlayers_) {
        if (gameState.players.find(id) != gameState.players.end()) {
            const auto& player = gameState.players.at(id);
            Vector3 topPos = { vp.pos.x, (PLAYER_HEIGHT * vp.scale) + LEVEL_TAG_OFFSET_Y, vp.pos.z };
            Vector2 screenPos = GetWorldToScreen(topPos, camera_);
            
            if (screenPos.x > 0 && screenPos.y > 0 && screenPos.x < GetScreenWidth() && screenPos.y < GetScreenHeight()) {
                std::string tag = "Lvl " + std::to_string(player.level) + " | " + player.teamName;
                int textW = MeasureText(tag.c_str(), LEVEL_TAG_FONT_SIZE);
                float rectX = screenPos.x - (textW / 2.0f) - LEVEL_TAG_PADDING_X;
                float rectY = screenPos.y - LEVEL_TAG_PADDING_Y;
                float rectW = textW + (LEVEL_TAG_PADDING_X * 2.0f);
                
                DrawRectangle(rectX, rectY, rectW, LEVEL_TAG_BG_HEIGHT, LEVEL_TAG_BG_COLOR);
                Color textColor = (id == gameState.selectedPlayerId) ? YELLOW : RAYWHITE;
                DrawText(tag.c_str(), screenPos.x - (textW / 2.0f), screenPos.y, LEVEL_TAG_FONT_SIZE, textColor);
            }
        }
    }
}

void RaylibRenderer::drawTileHUD(const data::GameState& gameState)
{
    if (gameState.selectedTileX != -1) {
        unsigned int index = gameState.selectedTileY * gameState.mapWidth + gameState.selectedTileX;
        if (index < gameState.map.size()) {
            const auto& res = gameState.map[index].resources;
            
            DrawRectangle(HUD_TILE_X, HUD_TILE_Y, HUD_WIDTH, HUD_HEIGHT, HUD_BG_COLOR);
            DrawRectangleLines(HUD_TILE_X, HUD_TILE_Y, HUD_WIDTH, HUD_HEIGHT, LIGHTGRAY);
            
            float currentY = HUD_TILE_Y + HUD_PADDING;
            float textX = HUD_TILE_X + HUD_PADDING;
            
            DrawText(TextFormat("Tile [%d, %d]", gameState.selectedTileX, gameState.selectedTileY), textX, currentY, HUD_TITLE_FONT_SIZE, GOLD);
            currentY += HUD_LINE_SPACING + 5.0f;
            
            DrawText(TextFormat("Food: %d", res.food), textX, currentY, HUD_TEXT_FONT_SIZE, RAYWHITE); currentY += HUD_LINE_SPACING;
            DrawText(TextFormat("Linemate: %d", res.linemate), textX, currentY, HUD_TEXT_FONT_SIZE, RAYWHITE); currentY += HUD_LINE_SPACING;
            DrawText(TextFormat("Deraumere: %d", res.deraumere), textX, currentY, HUD_TEXT_FONT_SIZE, RAYWHITE); currentY += HUD_LINE_SPACING;
            DrawText(TextFormat("Sibur: %d", res.sibur), textX, currentY, HUD_TEXT_FONT_SIZE, RAYWHITE); currentY += HUD_LINE_SPACING;
            DrawText(TextFormat("Mendiane: %d", res.mendiane), textX, currentY, HUD_TEXT_FONT_SIZE, RAYWHITE); currentY += HUD_LINE_SPACING;
            DrawText(TextFormat("Phiras: %d", res.phiras), textX, currentY, HUD_TEXT_FONT_SIZE, RAYWHITE); currentY += HUD_LINE_SPACING;
            DrawText(TextFormat("Thystame: %d", res.thystame), textX, currentY, HUD_TEXT_FONT_SIZE, RAYWHITE);
        }
    }
}

void RaylibRenderer::drawPlayerHUD(const data::GameState& gameState)
{
    if (gameState.selectedPlayerId != -1 && gameState.players.find(gameState.selectedPlayerId) != gameState.players.end()) {
        const auto& p = gameState.players.at(gameState.selectedPlayerId);
        float hudX = GetScreenWidth() - HUD_PLAYER_MARGIN_RIGHT;
        
        float playerHudHeight = HUD_HEIGHT + HUD_LINE_SPACING; 
        DrawRectangle(hudX, HUD_PLAYER_Y, HUD_WIDTH, playerHudHeight, HUD_BG_COLOR);
        DrawRectangleLines(hudX, HUD_PLAYER_Y, HUD_WIDTH, playerHudHeight, PURPLE);
        float currentY = HUD_PLAYER_Y + HUD_PADDING;
        float textX = hudX + HUD_PADDING;

        DrawText(TextFormat("Player #%d", p.id), textX, currentY, HUD_TITLE_FONT_SIZE, PURPLE);
        currentY += HUD_LINE_SPACING + 5.0f;
        
        DrawText(TextFormat("Level: %d", p.level), textX, currentY, HUD_TEXT_FONT_SIZE, RAYWHITE); currentY += HUD_LINE_SPACING;
        DrawText(TextFormat("Food: %d", p.inventory.food), textX, currentY, HUD_TEXT_FONT_SIZE, RAYWHITE); currentY += HUD_LINE_SPACING;
        DrawText(TextFormat("Linemate: %d", p.inventory.linemate), textX, currentY, HUD_TEXT_FONT_SIZE, RAYWHITE); currentY += HUD_LINE_SPACING;
        DrawText(TextFormat("Deraumere: %d", p.inventory.deraumere), textX, currentY, HUD_TEXT_FONT_SIZE, RAYWHITE); currentY += HUD_LINE_SPACING;
        DrawText(TextFormat("Sibur: %d", p.inventory.sibur), textX, currentY, HUD_TEXT_FONT_SIZE, RAYWHITE); currentY += HUD_LINE_SPACING;
        DrawText(TextFormat("Mendiane: %d", p.inventory.mendiane), textX, currentY, HUD_TEXT_FONT_SIZE, RAYWHITE); currentY += HUD_LINE_SPACING;
        DrawText(TextFormat("Phiras: %d", p.inventory.phiras), textX, currentY, HUD_TEXT_FONT_SIZE, RAYWHITE); currentY += HUD_LINE_SPACING;
        DrawText(TextFormat("Thystame: %d", p.inventory.thystame), textX, currentY, HUD_TEXT_FONT_SIZE, RAYWHITE);
    }
}

void RaylibRenderer::drawHUD(const data::GameState& gameState)
{
    drawTileHUD(gameState);
    drawPlayerHUD(gameState);
}


}