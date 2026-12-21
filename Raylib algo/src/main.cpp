#include <raylib.h>
#include "GameManager/GameManager.h"
#include "GameManager/GameManagerMenu.h"

int main()
{
    InitWindow(ScreenWidth, ScreenHeight, "guego");
    SetTargetFPS(60);
    
    std::unique_ptr<GameManager> manager = std::make_unique<GameManagerMenu>();
    
    while (!WindowShouldClose() && !manager->debeTerminar())
    {
        std::unique_ptr<GameManager> siguienteManager = manager->actualizar();
        if (siguienteManager != nullptr)
        {
            manager = std::move(siguienteManager);
        }
        
        BeginDrawing();
        
        manager->dibujar();
        
        EndDrawing();
    }
    
    CloseWindow();
    
    return 0;
}