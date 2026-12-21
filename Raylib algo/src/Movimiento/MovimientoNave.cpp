#include "MovimientoNave.h"

#include <algorithm>
#include <cmath>

namespace
{
    constexpr float DT_MAX = 1.0f / 30.0f;
    constexpr float DOS_PI = 6.28318530718f;
    constexpr float FRENADO_EXCESO = 500.0f;   // px/s^2
}

MovimientoNave::MovimientoNave(const Nave& nave, Vector2 posInicial, float anguloInicial)
    : nave(nave), pos(posInicial), angulo(anguloInicial), vel{0, 0}
{
}

float MovimientoNave::rapidez() const
{
    return std::sqrt(vel.x * vel.x + vel.y * vel.y);
}

void MovimientoNave::actualizar(float dt)
{
    dt = std::min(dt, DT_MAX);

    // Giro
    if (IsKeyDown(KEY_D)) angulo += nave.velocidadGiro() * dt;
    if (IsKeyDown(KEY_A)) angulo -= nave.velocidadGiro() * dt;
    angulo = std::fmod(angulo, DOS_PI);

    // Empuje hacia donde mira
    if (IsKeyDown(KEY_W))
    {
        vel.x += std::cos(angulo) * nave.aceleracion() * dt;
        vel.y += std::sin(angulo) * nave.aceleracion() * dt;
    }

    // Freno: reduce la velocidad sin invertirla
    if (IsKeyDown(KEY_S))
    {
        const float r = rapidez();
        const float recorte = nave.aceleracion() * dt;
        if (r <= recorte) vel = Vector2{0, 0};
        else { vel.x -= vel.x / r * recorte; vel.y -= vel.y / r * recorte; }
    }

    const float tope = nave.velocidadMax();
    const float r = rapidez();
    if (r > tope)
    {
        const float nueva = std::max(tope, r - FRENADO_EXCESO * dt);
        vel.x *= nueva / r;
        vel.y *= nueva / r;
    }

    pos.x += vel.x * dt;
    pos.y += vel.y * dt;
}