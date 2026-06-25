/*
** EPITECH PROJECT, 2025
** G-YEP-400-PAR-4-1-zappy-19
** File description:
** AssetManager.hpp
*/

#ifndef ZAPPY_GUI_GRAPHICS_ASSETMANAGER_HPP
#define ZAPPY_GUI_GRAPHICS_ASSETMANAGER_HPP

#include <vector>
#include <raylib.h>

namespace zappy::gui::graphics {
    class AssetManager {
    public:
        void load();
        void unload();

        const Model& getMapTile() const;
        const Model& getPlayer() const;
        const Texture2D& getEggTexture() const;
        const std::vector<Texture2D>& getResourceTextures() const;

    private:
        Model mapTile_{};
        Model player_{};
        Texture2D eggTexture_{};
        std::vector<Texture2D> resourceTextures_;
    };
}

#endif //ZAPPY_GUI_GRAPHICS_ASSETMANAGER_HPP
