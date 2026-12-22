#pragma once
#include "memory"
#include "raylib.h"

class TextureManager;

namespace
{
    constexpr float ScreenWidth = 1280;
    constexpr float ScreenHeight = 720;
}

class GameManager {
public:
    virtual ~GameManager() = default;
    
    virtual std::unique_ptr<GameManager> actualizar() = 0;
    virtual void dibujar(const TextureManager& texturas) const = 0;
    
    virtual bool debeTerminar() const { return false; }
};
