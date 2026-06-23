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
#include "IRenderer.hpp"
#include "Button.hpp"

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
        
        // Drawing entities
        void drawMap(const data::GameState& gameState);
        void drawResources(int x, int y, const data::Inventory& inv);
        void drawPlayers(const data::GameState& gameState);
        void drawEggs(const data::GameState& gameState);

        // UI Drawing methods
        void drawMenu(data::GameState& gameState);
        void drawSettings(data::GameState& gameState);
        void drawGame(data::GameState& gameState);

        // Settings methods
        void updateSettingsPositions(float centerX);
        void drawSettingsUI(float centerX);
        void handleSettingsClicks(data::GameState& gameState);

        // UI Elements
        Button playBtn_{ BTN_START_X, PLAY_BTN_Y, BTN_WIDTH, BTN_HEIGHT, "Play" };
        Button settingsBtn_{ BTN_START_X, SETTINGS_BTN_Y, BTN_WIDTH, BTN_HEIGHT, "Settings" };
        Button quitBtn_{ BTN_START_X, QUIT_BTN_Y, BTN_WIDTH, BTN_HEIGHT, "Quit" };
        Button backBtn_{ BACK_BTN_X, BACK_BTN_Y, BACK_BTN_WIDTH, BTN_HEIGHT, "Back" };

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

        // Players
        static constexpr float PLAYER_ELEVATION = 1.0f;
        static constexpr float PLAYER_RADIUS = 0.3f;
        static constexpr float PLAYER_HEIGHT = 1.0f;
        static constexpr int PLAYER_SLICES = 16;
        static constexpr float ANIM_SPEED = 6.0f;
        // Player Vision
        static constexpr float VISION_CONE_LENGTH = 1.5f;
        static constexpr float VISION_CONE_START_RADIUS = 0.0f;
        static constexpr float VISION_CONE_END_RADIUS = 0.8f;
        static constexpr Color VISION_CONE_COLOR = {255, 255, 0, 100};

        // Interface (UI)
        static constexpr int UI_FPS_X = 10;
        static constexpr int UI_FPS_Y = 10;
        static constexpr int UI_TITLE_X = 10;
        static constexpr int UI_TITLE_Y = 40;
        static constexpr int UI_TITLE_FONT_SIZE = 20;
        static constexpr const char* UI_TITLE_TEXT = "Zappy 3D";
    };
}

#endif //ZAPPY_RAYLIBRENDERER_HPP
