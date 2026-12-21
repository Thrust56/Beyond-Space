#include "MovimientoSuperficie.h"

#include <cmath>

namespace
{
    constexpr float VELOCIDAD = 280.0f;   // px/s

    // Centro de una celda en coordenadas del mundo
    Vector2 centroDe(Celda c)
    {
        return Vector2{c.x * TAM_TILE + TAM_TILE / 2.0f, c.y * TAM_TILE + TAM_TILE / 2.0f};
    }
}

MovimientoSuperficie::MovimientoSuperficie(const Superficie& mapa, Celda celdaInicial)
    : mapa(mapa),
      celda(celdaInicial),
      posVisual(centroDe(celdaInicial)),
      moviendose(false)
{
}

void MovimientoSuperficie::actualizar(float dt)
{
    // 1. Si está quieto, ver si se pidió un paso
    if (!moviendose)
    {
        Celda destino = celda;

        if (IsKeyDown(KEY_W))      destino.y--;
        else if (IsKeyDown(KEY_S)) destino.y++;
        else if (IsKeyDown(KEY_A)) destino.x--;
        else if (IsKeyDown(KEY_D)) destino.x++;

        if ((destino.x != celda.x || destino.y != celda.y) && mapa.esAccesible(destino))
        {
            celda = destino;
            moviendose = true;
        }
    }

    // 2. Si hay un paso en curso, acercar la posición visual al centro de la celda
    if (moviendose)
    {
        const Vector2 objetivo = centroDe(celda);
        const float dx = objetivo.x - posVisual.x;
        const float dy = objetivo.y - posVisual.y;
        const float distancia = std::sqrt(dx * dx + dy * dy);
        const float paso = VELOCIDAD * dt;

        if (distancia <= paso)
        {
            posVisual = objetivo;     // llegó: puede empezar otro paso en el próximo frame
            moviendose = false;
        }
        else
        {
            posVisual.x += dx / distancia * paso;
            posVisual.y += dy / distancia * paso;
        }
    }
}