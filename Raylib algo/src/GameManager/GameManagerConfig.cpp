#include "GameManagerConfig.h"
#include "GameManagerMenu.h"

GameManagerConfig::GameManagerConfig()
{
    botones.emplace_back(Rectangle 
        {atrasPos.x, atrasPos.y, botonesDim.x, botonesDim.y},
        BLUE, 
        "Atras", 
         [this] { siguiente = std::make_unique<GameManagerMenu>();});
    
    botones.emplace_back(Rectangle 
        {conf1Pos.x, conf1Pos.y, botonesDim.x, botonesDim.y},
        BLUE, 
        "Config 1", 
         [this] { });
    
    botones.emplace_back(Rectangle 
        {conf2Pos.x, conf2Pos.y, botonesDim.x, botonesDim.y},
        BLUE, 
        "Config 2", 
         [this] { });
}

std::unique_ptr<GameManager> GameManagerConfig::actualizar()
{
    for (Boton& boton : this->botones) boton.actualizar();
    return std::move(this->siguiente);
}

void GameManagerConfig::dibujar(const TextureManager& texturas) const
{
    ClearBackground(DARKGRAY);
    
    for (const Boton& boton : this->botones)
    {
        boton.dibujar();
    }
}
