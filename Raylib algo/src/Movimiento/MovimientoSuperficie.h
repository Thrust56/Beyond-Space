#pragma once
#include <raylib.h>

#include "../Mundo/Superficie.h"

class MovimientoSuperficie
{
private:
    const Superficie& mapa;
    Celda celda;          // posición lógica: cambia al instante al decidir el paso
    Vector2 posVisual;    // posición dibujada: se acerca a la celda a velocidad fija
    bool moviendose;

public:
    MovimientoSuperficie(const Superficie& mapa, Celda celdaInicial);

    Celda getCelda() const { return celda; }
    Vector2 getPosicion() const { return posVisual; }
    bool estaMoviendose() const { return moviendose; }

    void actualizar(float dt);
};