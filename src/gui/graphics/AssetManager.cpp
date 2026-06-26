/*
** EPITECH PROJECT, 2025
** G-YEP-400-PAR-4-1-zappy-19
** File description:
** AssetManager.cpp
*/

#include "AssetManager.hpp"
#include <filesystem>
#include <stdexcept>

namespace zappy::gui::graphics {

static void checkFile(const char* path) {
    if (!std::filesystem::exists(path))
        throw std::runtime_error(std::string("Asset not found: ") + path);
}

void AssetManager::load() {
    checkFile("assets/models/block-grass.glb");
    checkFile("assets/models/player.obj");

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
        checkFile(path);
        resourceTextures_.push_back(LoadTexture(path));
    }

    checkFile("assets/textures/Egg.png");
    eggTexture_ = LoadTexture("assets/textures/Egg.png");

    bgm_ = LoadMusicStream("assets/audio/bgm.mp3");
    broadcastSfx_ = LoadSound("assets/audio/broadcast.wav");
    incantationSfx_ = LoadSound("assets/audio/incantation.wav");
    deathSfx_ = LoadSound("assets/audio/death.wav");
    winSfx_ = LoadSound("assets/audio/win.wav");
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
    UnloadMusicStream(bgm_);
    UnloadSound(broadcastSfx_);
    UnloadSound(incantationSfx_);
    UnloadSound(deathSfx_);
    UnloadSound(winSfx_);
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
