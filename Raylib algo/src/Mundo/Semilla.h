#pragma once

// Funciones de mezcla con enteros sin signo: dan el mismo resultado en cualquier compilador.
// Ahí se apoya que la generación sea idéntica cada vez.

inline unsigned int mezclar(unsigned int h)
{
    h ^= h >> 16; h *= 0x7feb352dU;
    h ^= h >> 15; h *= 0x846ca68bU;
    h ^= h >> 16;
    return h;
}

// Semilla propia de cada planeta, derivada de la semilla de la partida y el índice del planeta.
// La usan Mundo (al crear el planeta) y Superficie (al generar el terreno): una sola fuente de verdad.
inline unsigned int semillaDePlaneta(unsigned int semillaMundo, int indice)
{
    return mezclar(semillaMundo ^ mezclar(static_cast<unsigned int>(indice) + 0x9e3779b9u));
}

// Número "al azar" pero fijo para una posición: no depende del orden en que se pidan
inline unsigned int hashCelda(unsigned int semilla, int x, int y)
{
    unsigned int h = mezclar(semilla ^ (static_cast<unsigned int>(x) * 0x85ebca6bu));
    return mezclar(h ^ (static_cast<unsigned int>(y) * 0xc2b2ae35u));
}