#pragma once
#include <raylib.h>
#include "Tile.h"
#include "AtlasTiles.h"

// Dónde tiene sentido un tipo de tile: no se puede construir pasto dentro de la nave ni una pared de nave en un planeta.
enum class Ambito : unsigned char { Superficie, Nave };

enum class ModoSprite : unsigned char
{
    Fijo,
    Autotile4,   // 16 variantes (N, E, S, O)
    Autotile8    // 47 variantes (blob con diagonales)
};

// Propiedades fijas de cada tipo de tile. No hay texturas acá: solo números.
// Quien tiene la textura es AtlasTiles; 'origen' dice qué parte del atlas usar.
struct DefTile
{
    bool solido;            // frena al jugador en las vistas de costado (interior de la nave)
    bool transitable;       // se puede pisar en la vista de arriba (superficie)
    Ambito ambito;
    int  grupoConexion;     // los tiles del mismo grupo "se unen" entre sí
    ModoSprite modo;        // Fijo, Autotile4 (16 variantes), Autotile8 (47), Animado
    int frames;
    float fps;
    Rectangle origen;       // dónde está en el atlas
    Color color;            // provisorio, hasta tener sprites (alfa 0 = no se dibuja)
};

const DefTile& def(TipoTile t);

// ¿Este número (por ejemplo, leído de un archivo) corresponde a un TipoTile?
bool tipoValido(int valor);

// Dibuja un tile en la posición (px, py) del mundo. Hoy es un cuadrado de color;
// cuando haya sprites, este es el único lugar que cambia.
void dibujarTile(TipoTile t, int px, int py, const AtlasTiles* atlas = nullptr, unsigned char mascara = 0);