#pragma once
#include "Celda.h"

// Versión del algoritmo de generación del terreno. Se guarda con cada partida:
// si algún día cambia la generación, las partidas viejas siguen usando la versión con la que se crearon.
constexpr int VERSION_GENERACION = 1;

// OJO: el tipo se guarda como número en el .sav. Los tipos nuevos van SIEMPRE al final;
// nunca reordenar ni insertar en el medio, o las partidas viejas cambian de tipo.
// Al agregar uno, sumarlo también en la tabla de DefTile.cpp (hay un static_assert que avisa si falta).
enum class TipoTile : unsigned char
{
    Pasto = 0,
    Tierra,
    Agua,
    Roca,
    Aire,
    Pared,
    Piso
};

// Una modificación hecha por el jugador sobre el terreno o la nave (construir, talar, etc.)
struct CambioTile
{
    Celda celda;
    TipoTile nuevo;
};