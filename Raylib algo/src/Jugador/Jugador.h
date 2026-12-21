#pragma once
#include <vector>

#include "Inventario.h"
#include "raylib.h"

class Jugador
{
private:
    Inventario inventario;

    
public:
    Jugador();
    ~Jugador();
    
    void definirPosicion();
    
    void dibujar();
};