#pragma once
#include <vector>
#include "Planeta.h"

// El mapa del espacio: los planetas. Se genera entero a partir de la semilla de la partida
// (es chico), así que no hace falta guardarlo.
class Mundo
{
private:
    std::vector<Planeta> planetas;

public:
    explicit Mundo(unsigned int semilla);

    // Índice del planeta sobre el que está la posición, o -1
    int planetaBajo(Vector2 pos) const;

    int cantidad() const { return (int)planetas.size(); }
    const Planeta& getPlaneta(int indice) const { return planetas[indice]; }

    void dibujar(Vector2 posNave) const;
};