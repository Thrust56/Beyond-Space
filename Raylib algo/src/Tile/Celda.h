#pragma once

// Tamaño de una celda en píxeles (mundo). Se usa para pasar de celda a posición en pantalla.
constexpr int TAM_TILE = 32;

// Una posición en la cuadrícula
struct Celda
{
    int x = 0;
    int y = 0;
};