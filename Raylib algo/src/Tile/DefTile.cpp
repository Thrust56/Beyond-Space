#include "DefTile.h"

#include "AtlasTiles.h"
#include "Autotile.h"

namespace
{
    constexpr int CANTIDAD = 7;

    // El orden es el del enum TipoTile.
    // Poner el origen de cada textura a partir del atlas_tiles.png
    const DefTile TABLA[CANTIDAD] = {
        /* Pasto  */ { false, true,  Ambito::Superficie, 0, ModoSprite::Autotile4, 1, 0.0f, {0, 0, 128, 128}, {90, 160, 70, 255}   },
        /* Tierra */ { false, true,  Ambito::Superficie, 0, ModoSprite::Autotile4, 1, 0.0f, {128, 0, 128, 128}, {140, 100, 60, 255}  },
        /* Agua   */ { false, false, Ambito::Superficie, 0, ModoSprite::Autotile4, 1, 0.0f, {384, 0, 128, 128}, {50, 110, 200, 255}  },
        /* Roca   */ { true,  false, Ambito::Superficie, 0, ModoSprite::Autotile4, 1, 0.0f, {256, 0, 128, 128}, {110, 110, 115, 255} },
        /* Aire   */ { false, true,  Ambito::Nave      , 0, ModoSprite::Fijo,      1, 0.0f, {0, 0, 0, 0}, {0, 0, 0, 0}         },
        /* Pared  */ { true,  false, Ambito::Nave      , 0, ModoSprite::Autotile4, 1, 0.0f, {0, 128, 128, 128}, {100, 105, 120, 255} },
        /* Piso   */ { true,  false, Ambito::Nave      , 0, ModoSprite::Fijo,      1, 0.0f, {0, 0, 0, 0}, {120, 125, 140, 255} },
    };

    static_assert(CANTIDAD == static_cast<int>(TipoTile::Piso) + 1,
                  "Falta (o sobra) una fila en TABLA: tiene que haber una por cada TipoTile");
}

const DefTile& def(TipoTile t)
{
    const int i = static_cast<int>(t);
    return TABLA[(i >= 0 && i < CANTIDAD) ? i : 0];   // un valor inválido no se sale de la tabla
}

bool tipoValido(int valor)
{
    return valor >= 0 && valor < CANTIDAD;
}

void dibujarTile(TipoTile t, int px, int py, 
    const AtlasTiles* atlas, unsigned char mascara)
{
    const DefTile& d = def(t);
    
    if (atlas == nullptr || atlas->sprite.id == 0 || d.origen.width <= 0.0f || d.origen.height <= 0.0f)
        {
        if (d.color.a == 0) return;
        DrawRectangle(px, py, TAM_TILE, TAM_TILE, d.color);
        }
    
    else
    {
        Rectangle src = d.origen;
    
        if (d.modo == ModoSprite::Autotile4) src = cuadroAutotile(d, mascara);
    
        DrawTextureRec(atlas->sprite, src, 
            Vector2{static_cast<float>(px), static_cast<float>(py)}, WHITE);
    }
}