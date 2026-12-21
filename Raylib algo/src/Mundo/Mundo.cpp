#include "Mundo.h"

#include <random>

#include "Semilla.h"

namespace
{
    constexpr int NUM_PLANETAS = 100;
    constexpr int MITAD_AREA = 120000;     // los planetas caen en un cuadrado de +-12000
    constexpr int SEPARACION = 800;       // espacio libre mínimo entre planetas
    constexpr int INTENTOS = 2000;

    long long cuadrado(long long v) { return v * v; }
}

Mundo::Mundo(unsigned int semilla)
{
    // Solo enteros y el motor mt19937 (portable): las posiciones salen iguales siempre
    std::mt19937 azar(semilla);

    for (int i = 0; i < NUM_PLANETAS; i++)
    {
        for (int intento = 0; intento < INTENTOS; intento++)
        {
            const int radio = 200 + (int)(azar() % 401);
            int x, y;

            if (i == 0)
            {
                // El primero siempre queda cerca de donde empieza la nave, para poder llegar
                const int signo = (azar() & 1u) ? 1 : -1;
                x = signo * (1200 + (int)(azar() % 700));
                y = (int)(azar() % 1001) - 500;
            }
            else
            {
                x = (int)(azar() % (2 * MITAD_AREA + 1)) - MITAD_AREA;
                y = (int)(azar() % (2 * MITAD_AREA + 1)) - MITAD_AREA;
            }

            // No encima del punto de partida (0,0) ni de otro planeta
            bool libre = cuadrado(x) + cuadrado(y) >= cuadrado(radio + 400);
            for (const Planeta& p : planetas)
            {
                const long long minimo = (long long)radio + (long long)p.getRadio() + SEPARACION;
                if (cuadrado(x - (long long)p.getPosicion().x) + cuadrado(y - (long long)p.getPosicion().y) < cuadrado(minimo))
                    libre = false;
            }

            if (libre)
            {
                planetas.emplace_back(nullptr, Vector2{(float)x, (float)y}, (float)radio,
                                      semillaDePlaneta(semilla, (int)planetas.size()));
                break;
            }
        }
    }
}

int Mundo::planetaBajo(Vector2 pos) const
{
    for (int i = 0; i < (int)planetas.size(); i++)
        if (planetas[i].puedeAterrizar(pos)) return i;
    return -1;
}

void Mundo::dibujar(Vector2 posNave) const
{
    for (const Planeta& p : planetas) p.dibujar(posNave);
}
