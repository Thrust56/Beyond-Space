#pragma once
#include "memory"
#include "raylib.h"

namespace
{
    constexpr float ScreenWidth = 1280;
    constexpr float ScreenHeight = 720;
}

class GameManager {
public:
    virtual ~GameManager() = default;
    
    virtual std::unique_ptr<GameManager> actualizar() = 0;
    virtual void dibujar() const = 0;
    
    virtual bool debeTerminar() const { return false; }
};
