#pragma once
#include <vector>
#include "GameManager.h"
#include "../Boton/Boton.h"

class GameManagerConfig : public GameManager
{
private:
    std::vector<Boton> botones;
    std::unique_ptr<GameManager> siguiente; 
    Vector2 botonesDim = {200, 80};
    
    Vector2 conf1Pos = {80, 300};
    Vector2 conf2Pos = {80, 500};
    Vector2 atrasPos = {30, 100};
    
    bool terminar = false;

public:
    GameManagerConfig();
    
    bool debeTerminar() const override {return this->terminar;}
    std::unique_ptr<GameManager> actualizar() override ;
    void dibujar(const TextureManager& texturas) const override;
};
