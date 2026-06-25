/*
** EPITECH PROJECT, 2025
** G-YEP-400-PAR-4-1-zappy-19
** File description:
** RaylibRenderer.hpp
*/

#ifndef ZAPPY_RAYLIBRENDERER_HPP
#define ZAPPY_RAYLIBRENDERER_HPP

#include <raylib.h>
#include <unordered_map>
#include <vector>
#include "IRenderer.hpp"
#include "Button.hpp"
#include "AssetManager.hpp"

namespace zappy::gui::graphics {
    class RaylibRenderer : public IRenderer {
    public:
        RaylibRenderer();
        ~RaylibRenderer() override;

        void init(int width, int height, const std::string& title) override;
        void close() override;
        void draw(data::GameState& gameState) override;
        bool shouldClose() const override;

    private:
        Camera3D camera_;
        AssetManager assetManager_;
        std::vector<Vector3> stars_;

        struct VisualPlayer {
            Vector3 pos;
            Vector3 targetPos;    
            Vector3 dir;         
            Vector3 targetDir; 
            float scale;          
            bool isDying;
        };
        std::unordered_map<int, VisualPlayer> visualPlayers_;

        void updatePlayerAnimations(const data::GameState& gameState);
        void syncVisualPlayers(const data::GameState& gameState);
        void markDyingPlayers(const data::GameState& gameState);
        void animateVisualPlayers(float dt);
        void applyCameraPreset(int preset, const data::GameState& gameState);

        // Drawing entities
        void drawMap(const data::GameState& gameState);
        void drawFOV(const data::GameState& gameState);
        void drawSky();
        void drawResources(float x, float y, const data::Inventory& inv);
        void drawPlayers(const data::GameState& gameState);
        void drawEggs(const data::GameState& gameState);
        void drawWinScreen(data::GameState& gameState);
        void drawIncantations(const data::GameState& gameState);
        void drawBroadcasts(data::GameState& gameState);
        void draw3DScene(data::GameState& gameState);

        // UI Drawing methods
        void drawEventLog(const data::GameState& gameState);
        void updateCustomCamera();
        void drawTopHUD(const data::GameState& gameState);
        void drawMenu(data::GameState& gameState);
        void drawSettings(data::GameState& gameState);
        void drawGame(data::GameState& gameState);
        void handleRaycast(data::GameState& gameState);
        void handleGameInput(data::GameState& gameState);
        void updateMenuLayout(float centerX, float centerY);
        void handleMenuClicks(data::GameState& gameState);
        void drawFloatingLevels(const data::GameState& gameState);
        void drawTileHUD(const data::GameState& gameState);
        void drawPlayerHUD(const data::GameState& gameState);
        void drawHUD(const data::GameState& gameState);
        void checkPlayerCollisions(Ray ray, float& closestDist, int& selectedPlayerId);
        void checkTileCollisions(Ray ray, float& closestDist, int& selectedTileX, int& selectedTileY, int mapWidth, int mapHeight);

        // Settings methods
        void updateSettingsPositions(float centerX);
        void drawSettingsUI(float centerX);
        void handleSettingsClicks(data::GameState& gameState);

        // UI Elements
        Button playBtn_{ BTN_START_X, PLAY_BTN_Y, BTN_WIDTH, BTN_HEIGHT, "Play" };
        Button settingsBtn_{ BTN_START_X, SETTINGS_BTN_Y, BTN_WIDTH, BTN_HEIGHT, "Settings" };
        Button quitBtn_{ BTN_START_X, QUIT_BTN_Y, BTN_WIDTH, BTN_HEIGHT, "Quit" };
        Button backBtn_{ BACK_BTN_X, BACK_BTN_Y, BACK_BTN_WIDTH, BTN_HEIGHT, "Back" };
        Button winMenuBtn_{ 0, 0, BTN_WIDTH, BTN_HEIGHT, "Main Menu" };

        // Settings Elements
        Button res1080Btn_{ 0, 0, BTN_WIDTH, BTN_HEIGHT, "1920x1080" };
        Button res720Btn_{ 0, 0, BTN_WIDTH, BTN_HEIGHT, "1280x720" };
        Button fullscreenBtn_{ 0, 0, BTN_WIDTH, BTN_HEIGHT, "Toggle Fullscreen" };
        Button fps60Btn_{ 0, 0, BTN_WIDTH, BTN_HEIGHT, "60 FPS" };
        Button fps120Btn_{ 0, 0, BTN_WIDTH, BTN_HEIGHT, "120 FPS" };
        static constexpr const char* UI_SETTINGS_TITLE = "SETTINGS";
        static constexpr int UI_SETTINGS_FONT_SIZE = 40;
        static constexpr float UI_SETTINGS_Y = 100.0f;

        static constexpr float SETTINGS_ROW_START_Y = 200.0f;
        static constexpr float SETTINGS_ROW_GAP = 80.0f;
        static constexpr float SETTINGS_COL_GAP = 10.0f;

        // UI Layout Constants
        static constexpr float WINDOW_WIDTH = 1920.0f;
        static constexpr float WINDOW_HEIGHT = 1080.0f;

        static constexpr float BTN_WIDTH = 200.0f;
        static constexpr float BTN_HEIGHT = 50.0f;
        static constexpr float BTN_SPACING = 20.0f;

        // Derived center positions for main menu
        static constexpr float CENTER_X = WINDOW_WIDTH / 2.0f;
        static constexpr float CENTER_Y = WINDOW_HEIGHT / 2.0f;
        static constexpr float BTN_START_X = CENTER_X - (BTN_WIDTH / 2.0f);

        static constexpr float PLAY_BTN_Y = CENTER_Y - BTN_HEIGHT - BTN_SPACING;
        static constexpr float SETTINGS_BTN_Y = CENTER_Y;
        static constexpr float QUIT_BTN_Y = CENTER_Y + BTN_HEIGHT + BTN_SPACING;

        // Back button specifics
        static constexpr float BACK_BTN_X = 50.0f;
        static constexpr float BACK_BTN_Y = 50.0f;
        static constexpr float BACK_BTN_WIDTH = 150.0f;
        // Window & Camera
        static constexpr int TARGET_FPS = 120;
        static constexpr float CAMERA_INIT_POS_X = 10.0f;
        static constexpr float CAMERA_INIT_POS_Y = 15.0f;
        static constexpr float CAMERA_INIT_POS_Z = 10.0f;
        static constexpr float CAMERA_INIT_TARGET_X = 0.0f;
        static constexpr float CAMERA_INIT_TARGET_Y = 0.0f;
        static constexpr float CAMERA_INIT_TARGET_Z = 0.0f;
        static constexpr float CAMERA_UP_X = 0.0f;
        static constexpr float CAMERA_UP_Y = 1.0f;
        static constexpr float CAMERA_UP_Z = 0.0f;
        static constexpr float CAMERA_FOVY = 45.0f;

        // Map & Grid
        static constexpr float TILE_SIZE = 1.0f;
        static constexpr float TILE_SPACING = 1.0f;
        static constexpr int GRID_SLICES = 20;
        static constexpr float GRID_SPACING = 1.0f;
        static constexpr Color TILE_COLOR_EVEN = {100, 180, 100, 255};
        static constexpr Color TILE_COLOR_ODD = {80, 150, 80, 255};
        static constexpr Color BG_COLOR = {30, 30, 40, 255};

        // Resources
        static constexpr float RESOURCE_ELEVATION = 0.6f;
        static constexpr float RESOURCE_RADIUS = 0.1f;
        static constexpr float FOOD_OFFSET_X = -0.2f;
        static constexpr float FOOD_OFFSET_Z = -0.2f;
        static constexpr float LINEMATE_OFFSET_X = 0.2f;
        static constexpr float LINEMATE_OFFSET_Z = -0.2f;
        static constexpr float SIBUR_OFFSET_X = -0.2f;
        static constexpr float SIBUR_OFFSET_Z = 0.2f;
        static constexpr float DERAUMERE_OFFSET_X = 0.2f;
        static constexpr float DERAUMERE_OFFSET_Z = 0.2f;
        static constexpr float MENDIANE_OFFSET_X = 0.0f;
        static constexpr float MENDIANE_OFFSET_Z = -0.3f;
        static constexpr float PHIRAS_OFFSET_X = -0.3f;
        static constexpr float PHIRAS_OFFSET_Z = 0.0f;
        static constexpr float THYSTAME_OFFSET_X = 0.3f;
        static constexpr float THYSTAME_OFFSET_Z = 0.0f;

        // Players
        static constexpr float PLAYER_ELEVATION = 1.0f;
        static constexpr float PLAYER_RADIUS = 0.3f;
        static constexpr float PLAYER_HEIGHT = 1.0f;
        static constexpr int PLAYER_SLICES = 16;
        static constexpr float ANIM_SPEED = 6.0f;

        // Interface (UI)
        static constexpr int UI_FPS_X = 10;
        static constexpr int UI_FPS_Y = 10;
        static constexpr int UI_TITLE_X = 10;
        static constexpr int UI_TITLE_Y = 40;
        static constexpr int UI_TITLE_FONT_SIZE = 20;
        static constexpr const char* UI_TITLE_TEXT = "Zappy 3D";
        // Constantes Raycast
        static constexpr float RAYCAST_MAX_DIST = 9999.0f;
        static constexpr float TILE_HITBOX_HEIGHT = 0.1f;

        // Constantes Floating Levels
        static constexpr float LEVEL_TAG_OFFSET_Y = 0.5f;
        static constexpr int LEVEL_TAG_FONT_SIZE = 16;
        static constexpr float LEVEL_TAG_PADDING_X = 4.0f;
        static constexpr float LEVEL_TAG_PADDING_Y = 2.0f;
        static constexpr float LEVEL_TAG_BG_HEIGHT = 20.0f;
        static constexpr Color LEVEL_TAG_BG_COLOR = {0, 0, 0, 180}; // Noir semi-transparent

        // Constantes HUD (inventory)
        static constexpr float HUD_WIDTH = 220.0f;
        static constexpr float HUD_HEIGHT = 280.0f;
        static constexpr float HUD_PADDING = 10.0f;
        static constexpr float HUD_TILE_X = 10.0f;
        static constexpr float HUD_TILE_Y = 100.0f;
        static constexpr float HUD_PLAYER_MARGIN_RIGHT = HUD_WIDTH + 10.0f;
        static constexpr float HUD_PLAYER_Y = 100.0f;
        static constexpr Color HUD_BG_COLOR = {30, 30, 30, 200};
        static constexpr int HUD_TITLE_FONT_SIZE = 20;
        static constexpr int HUD_TEXT_FONT_SIZE = 16;
        static constexpr float HUD_LINE_SPACING = 25.0f;
    };
}

#endif //ZAPPY_RAYLIBRENDERER_HPP
