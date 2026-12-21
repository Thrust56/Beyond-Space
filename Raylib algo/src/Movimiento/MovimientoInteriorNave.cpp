#include "MovimientoInteriorNave.h"

#include <algorithm>
#include <cmath>

namespace
{
    constexpr float ANCHO = 20.0f;
    constexpr float ALTO = 28.0f;
    constexpr float VELOCIDAD = 300.0f;      // px/s
    constexpr float DT_MAX = 1.0f / 30.0f;   // si el juego se traba, no avanzar saltos enormes
    constexpr float EPS = 0.001f;
}

MovimientoInteriorNave::MovimientoInteriorNave(const InteriorNave& interior, Vector2 posInicial)
    : interior(interior), pos(posInicial)
{
}

Rectangle MovimientoInteriorNave::getCaja() const
{
    return Rectangle{pos.x - ANCHO / 2, pos.y - ALTO, ANCHO, ALTO};
}

int MovimientoInteriorNave::getColumna() const
{
    return (int)std::floor(pos.x / TAM_TILE);
}

void MovimientoInteriorNave::actualizar(float dt)
{
    dt = std::min(dt, DT_MAX);

    float dir = 0;
    if (IsKeyDown(KEY_D)) dir += 1;
    if (IsKeyDown(KEY_A)) dir -= 1;
    if (dir == 0) return;

    pos.x += dir * VELOCIDAD * dt;

    // Colisión con paredes: se revisan las filas que ocupa el cuerpo
    const Rectangle c = getCaja();
    const int y0 = (int)std::floor(c.y / TAM_TILE);
    const int y1 = (int)std::floor((c.y + c.height - EPS) / TAM_TILE);
    const int x0 = (int)std::floor(c.x / TAM_TILE);
    const int x1 = (int)std::floor((c.x + c.width - EPS) / TAM_TILE);

    for (int y = y0; y <= y1; y++)
    {
        for (int x = x0; x <= x1; x++)
        {
            if (!interior.esSolido(x, y)) continue;

            if (dir > 0) pos.x = x * (float)TAM_TILE - ANCHO / 2;          // chocó con su derecha
            else         pos.x = (x + 1) * (float)TAM_TILE + ANCHO / 2;    // chocó con su izquierda
            return;
        }
    }
}