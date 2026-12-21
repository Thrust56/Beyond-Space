#include "Nave.h"
#include <cmath>

Nave::Nave(const DatosNave& datos)
    : datos(datos)
{
}

void Nave::dibujar(Vector2 pos, float angulo) const
{
    // Un triángulo regular: el primer vértice (la punta) queda en la dirección del ángulo
    DrawPoly(pos, 3, 16.0f, angulo * RAD2DEG, SKYBLUE);
    Vector2 posNueva = {
        pos.x + 16.0f * cosf(angulo),
        pos.y + 16.0f * sinf(angulo)
    };
    DrawPoly(posNueva, 3, 8.0f, angulo * RAD2DEG, RED);
}