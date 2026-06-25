/*
** EPITECH PROJECT, 2025
** G-YEP-400-PAR-4-1-zappy-19
** File description:
** AssetManager.cpp
*/

#include "AssetManager.hpp"

namespace zappy::gui::graphics {

void AssetManager::load() {
    mapTile_ = LoadModel("assets/models/block-grass.glb");
    player_ = LoadModel("assets/models/player.obj");

    for (const char* path : {
        "assets/textures/food.png",
        "assets/textures/linemate.png",
        "assets/textures/deraumere.png",
        "assets/textures/sibur.png",
        "assets/textures/mendiane.png",
        "assets/textures/phiras.png",
        "assets/textures/thystame.png"
    }) {
        resourceTextures_.push_back(LoadTexture(path));
    }

    eggTexture_ = LoadTexture("assets/textures/Egg.png");
}

void AssetManager::unload()
{
    UnloadModel(mapTile_);
    UnloadModel(player_);
    UnloadTexture(eggTexture_);
    for (auto& tex : resourceTextures_) {
        UnloadTexture(tex);
    }
    resourceTextures_.clear();
}

const Model& AssetManager::getMapTile() const
{
    return mapTile_;
}

const Model& AssetManager::getPlayer() const
{
    return player_;
}

const Texture2D& AssetManager::getEggTexture() const
{
    return eggTexture_;
}

const std::vector<Texture2D>& AssetManager::getResourceTextures() const
{
    return resourceTextures_;
}


}
