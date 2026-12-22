#include <raylib.h>
#include "GameManager/GameManager.h"
#include "GameManager/GameManagerMenu.h"
#include "Texturas/TextureManager.h"


int main()
{
    InitWindow(static_cast<int>(ScreenWidth), static_cast<int>(ScreenHeight), "Beyond Space");
    SetTargetFPS(60);
    
    const TextureManager texturas;
    
    std::unique_ptr<GameManager> manager = std::make_unique<GameManagerMenu>();
    
    while (!WindowShouldClose() && !manager->debeTerminar())
    {
        std::unique_ptr<GameManager> siguienteManager = manager->actualizar();
        if (siguienteManager != nullptr)
        {
            manager = std::move(siguienteManager);
        }
        
        BeginDrawing();
        
        manager->dibujar(texturas);
        
        EndDrawing();
    }
    
    CloseWindow();
    
    return 0;
}
