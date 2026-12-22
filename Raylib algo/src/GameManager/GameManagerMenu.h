#pragma once
#include <vector>

#include "GameManager.h"
#include "raylib.h"
#include "../Boton/Boton.h"

class GameManagerMenu : public GameManager
{
private:
    Vector2 botonesDim = {200, 80};
    std::vector<Boton> botones;
    std::unique_ptr<GameManager> siguiente;
    
    bool terminar = false;
    
public:
    GameManagerMenu();
    bool debeTerminar() const override {return this->terminar;}
    std::unique_ptr<GameManager> actualizar() override;
    void dibujar(const TextureManager& texturas) const override;
};
