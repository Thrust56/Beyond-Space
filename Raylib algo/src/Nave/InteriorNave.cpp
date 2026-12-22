#include "InteriorNave.h"
#include "../Tile/Autotile.h"
#include <cstring>

namespace
{
    // La plantilla: '#' pared, '=' piso, '.' aire. Todas las filas deben medir lo mismo.
    // Más adelante puede haber una por nivel de casco, o cargarse de un archivo.
    const char* const PLANTILLA[] = {
        "##############################",
        "#............................#",
        "#............................#",
        "#............................#",
        "#............................#",
        "==============================",
    };
    constexpr int FILAS = sizeof(PLANTILLA) / sizeof(PLANTILLA[0]);

    TipoTile deCaracter(char c)
    {
        switch (c)
        {
        case '#': return TipoTile::Pared;
        case '=': return TipoTile::Piso;
        default:  return TipoTile::Aire;
        }
    }
}

InteriorNave::InteriorNave(const std::vector<CambioTile>& cambios)
    : ancho((int)std::strlen(PLANTILLA[0])), alto(FILAS),
      puerta{0, 0, 0, 0}, cabina{0, 0, 0, 0}
{
    base.resize((size_t)ancho * alto);
    for (int y = 0; y < alto; y++)
        for (int x = 0; x < ancho; x++)
            base[y * ancho + x] = deCaracter(PLANTILLA[y][x]);
    actual = base;

    // Puerta y cabina, apoyadas en el piso (en píxeles, no en tiles)
    const float piso = (alto - 1) * (float)TAM_TILE;
    puerta = Rectangle{8.0f * TAM_TILE, piso - 2.0f * TAM_TILE, (float)TAM_TILE, 2.0f * TAM_TILE};     // 1x2 tiles
    cabina = Rectangle{26.0f * TAM_TILE, piso - 2.0f * TAM_TILE, 3.0f * TAM_TILE, 2.0f * TAM_TILE};    // 3x2, pegada a la pared del fondo

    // Los cambios guardados pasan por las mismas reglas que la construcción: lo inválido se ignora
    for (const CambioTile& c : cambios) modificar(c.celda, c.nuevo);
}

bool InteriorNave::enLimites(Celda c) const
{
    return c.x >= 0 && c.y >= 0 && c.x < ancho && c.y < alto;
}

bool InteriorNave::ocupadaPorInteraccion(Celda c) const
{
    const Rectangle celda{(float)c.x * TAM_TILE, (float)c.y * TAM_TILE, (float)TAM_TILE, (float)TAM_TILE};
    return CheckCollisionRecs(celda, puerta) || CheckCollisionRecs(celda, cabina);
}

TipoTile InteriorNave::tipoEn(Celda c) const
{
    return enLimites(c) ? actual[c.y * ancho + c.x] : TipoTile::Pared;
}

bool InteriorNave::esSolido(int x, int y) const
{
    return def(tipoEn(Celda{x, y})).solido;
}

bool InteriorNave::modificar(Celda c, TipoTile nuevo)
{
    if (!enLimites(c)) return false;
    if (def(nuevo).ambito != Ambito::Nave) return false;
    if (ocupadaPorInteraccion(c)) return false;

    actual[c.y * ancho + c.x] = nuevo;
    return true;
}

std::vector<CambioTile> InteriorNave::getCambios() const
{
    std::vector<CambioTile> lista;   // se recorre por filas: ya sale ordenado
    for (int y = 0; y < alto; y++)
        for (int x = 0; x < ancho; x++)
            if (actual[y * ancho + x] != base[y * ancho + x])
                lista.push_back(CambioTile{Celda{x, y}, actual[y * ancho + x]});
    return lista;
}

Vector2 InteriorNave::puntoInicio() const
{
    return Vector2{27.0f * TAM_TILE, (alto - 1) * (float)TAM_TILE};   // los pies justo sobre el piso
}

Vector2 InteriorNave::salidaPuerta() const
{
    return Vector2{puerta.x + puerta.width / 2, (alto - 1) * (float)TAM_TILE};
}

unsigned char InteriorNave::mascaraEn(Celda c) const
{
    const TipoTile t = tipoEn(c);
    auto conecta = [&](int dx, int dy) {
        const Celda v{c.x + dx, c.y + dy};
        return enLimites(v) && seConectan(t, tipoEn(v));
    };
    return mascara4(conecta(0, -1), conecta(1, 0), conecta(0, 1), conecta(-1, 0));
}

void InteriorNave::dibujar(bool puertaHabilitada, const AtlasTiles* atlas) const
{
    ClearBackground(Color{25, 28, 38, 255});
    
    for (int y = 0; y < alto; y++)
        for (int x = 0; x < ancho; x++)
        {
            const TipoTile tileActual = tipoEn(Celda{x, y});
            const unsigned char mascara = mascaraEn(Celda{x, y});
            
            dibujarTile(actual[y * ancho + x], x * TAM_TILE, y * TAM_TILE, atlas, mascara);
        }

    // Puerta: marco oscuro y hoja verde (habilitada) o gris (bloqueada)
    DrawRectangleRec(puerta, Color{50, 55, 65, 255});
    DrawRectangleRec(Rectangle{puerta.x + 4, puerta.y + 4, puerta.width - 8, puerta.height - 4},
                     puertaHabilitada ? Color{70, 190, 100, 255} : Color{85, 88, 98, 255});

    // Cabina: consola azul con una ventana
    DrawRectangleRec(cabina, Color{40, 70, 110, 255});
    DrawRectangleRec(Rectangle{cabina.x + 8, cabina.y + 8, cabina.width - 16, 20}, Color{140, 200, 240, 255});
}