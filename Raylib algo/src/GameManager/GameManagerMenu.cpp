#include "GameManagerMenu.h"
#include <ios>

#include "GameManagerConfig.h"
#include "GameManagerMenuPartida.h"

GameManagerMenu::GameManagerMenu()
{
    botones.emplace_back(Rectangle 
        {(ScreenWidth / 2) - (botonesDim.x / 2), 100, 
        botonesDim.x, botonesDim.y},
        BLUE, 
        "Inicio", 
         [this] { siguiente = std::make_unique<GameManagerMenuPartida>(); });
    
    botones.emplace_back(Rectangle 
    {(ScreenWidth / 2) - (botonesDim.x / 2), 200, 
        botonesDim.x, botonesDim.y},
        BLUE, 
        "Config", 
         [this] { siguiente = std::make_unique<GameManagerConfig>(); });
    
    botones.emplace_back(Rectangle 
    {(ScreenWidth / 2) - (botonesDim.x / 2), 300, 
            botonesDim.x, botonesDim.y},
        BLUE, 
        "Salir", 
         [this] { terminar = true; });
}

std::unique_ptr<GameManager> GameManagerMenu::actualizar()
{
    for (Boton& boton : this->botones) boton.actualizar();
    return std::move(this->siguiente);
}

void GameManagerMenu::dibujar(const TextureManager& texturas) const
{
    ClearBackground(BLACK);
    
    for (const Boton& boton : this->botones)
    {
        boton.dibujar();
    }
}
