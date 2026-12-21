#pragma once
#include <raylib.h>
#include "../Nave/InteriorNave.h"

// Movimiento dentro de la nave: solo horizontal, sobre el piso donde está parado.
// Para cambiar de piso o de habitación (escaleras, puertas) se usa setPosicion().
class MovimientoInteriorNave
{
private:
    const InteriorNave& interior;
    Vector2 pos;    // los pies, centrado: x al medio del cuerpo, y en la planta de los pies

public:
    MovimientoInteriorNave(const InteriorNave& interior, Vector2 posInicial);

    void actualizar(float dt);

    Vector2 getPosicion() const { return pos; }    // los pies
    Rectangle getCaja() const;                     // el cuerpo, para dibujar
    int getColumna() const;                        // columna del tile en que está, para detectar escaleras y puertas cerca

    // Lo usan las escaleras y las puertas para llevar al jugador a otro piso o habitación
    void setPosicion(Vector2 pies) { pos = pies; }
};