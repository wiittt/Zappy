#pragma once
#include "IRenderer.hpp"
#include <raylib.h>

namespace zappy::gui::graphics {
    class RaylibRenderer : public IRenderer {
    public:
        RaylibRenderer();
        ~RaylibRenderer() override;

        void init(int width, int height, const std::string& title) override;
        void close() override;
        void draw(const data::GameState& gameState) override;
        bool shouldClose() const override;

    private:
        Vector2 cartesianToIsometric(int x, int y);
    };
}
