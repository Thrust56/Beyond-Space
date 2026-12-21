#pragma once
#include <raylib.h>

#include "../Nave/Nave.h"

// Vuelo en el espacio con inercia: W acelera hacia donde mira, S frena, A y D giran.
// Los límites (velocidad máxima, aceleración, giro) los lee de la Nave en cada frame,
// así una mejora se nota al instante.
class MovimientoNave
{
private:
    const Nave& nave;
    Vector2 pos;
    float angulo;     // radianes; 0 = hacia la derecha, crece en sentido horario en pantalla
    Vector2 vel;      // px/s

public:
    MovimientoNave(const Nave& nave, Vector2 posInicial, float anguloInicial);

    void actualizar(float dt);

    Vector2 getPosicion() const { return pos; }
    float getAngulo() const { return angulo; }
    Vector2 getVelocidad() const { return vel; }
    float rapidez() const;
};