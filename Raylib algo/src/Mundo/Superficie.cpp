#include "Superficie.h"

#include <algorithm>
#include <cmath>
#include <cstdlib>

#include "Semilla.h"
#include "../Tile/Autotile.h"

namespace // Namespace para el ruido y la generación de la superficie de los planetas
{
    // División entera redondeando hacia abajo (también para negativos)
    int divPiso(int a, int b)
    {
        int q = a / b;
        if ((a % b != 0) && ((a < 0) != (b < 0))) q--;
        return q;
    }

    int valorEnRed(unsigned int semilla, int gx, int gy)
    {
        return static_cast<int>(hashCelda(semilla, gx, gy) >> 24);   // 0..255
    }

    // Ruido de valores con enteros: una grilla de valores al azar, interpolados con suavidad.
    // Solo usa enteros, para que el resultado sea idéntico en cualquier compilador.
    int ruidoOctava(unsigned int semilla, int x, int y, int escala)
    {
        const int gx = divPiso(x, escala), gy = divPiso(y, escala);
        const int fx = x - gx * escala, fy = y - gy * escala;
        const int tx = fx * 256 / escala, ty = fy * 256 / escala;
        const int sx = tx * tx * (768 - 2 * tx) / 65536;   // suavizado, 0..256
        const int sy = ty * ty * (768 - 2 * ty) / 65536;

        const int v00 = valorEnRed(semilla, gx, gy),     v10 = valorEnRed(semilla, gx + 1, gy);
        const int v01 = valorEnRed(semilla, gx, gy + 1), v11 = valorEnRed(semilla, gx + 1, gy + 1);

        const int a = v00 + (v10 - v00) * sx / 256;
        const int b = v01 + (v11 - v01) * sx / 256;
        return a + (b - a) * sy / 256;
    }

    // Tres octavas: formas grandes más detalles más chicos. Resultado 0..255.
    int ruido(unsigned int semilla, int x, int y)
    {
        return (ruidoOctava(semilla, x, y, 48) * 4
              + ruidoOctava(semilla ^ 0x1u, x, y, 24) * 2
              + ruidoOctava(semilla ^ 0x2u, x, y, 12)) / 7;
    }
}

Superficie::Superficie(unsigned int semillaMundo, int planeta, int version, const std::vector<CambioTile>& cambiosIniciales)
    : semilla(semillaDePlaneta(semillaMundo, planeta)),
      version(version),
      ultimoChunkX(-1),
      ultimoChunkY(-1)
{
    // Un archivo dañado o de otra versión no debe poder poner tiles de nave en un planeta ni salirse del mapa
    for (const CambioTile& c : cambiosIniciales)
        if (enLimites(c.celda) && def(c.nuevo).ambito == Ambito::Superficie)
            cambios[clave(c.celda.x, c.celda.y)] = c.nuevo;
}

std::uint64_t Superficie::clave(int a, int b)
{
    return (static_cast<std::uint64_t>(static_cast<std::uint32_t>(a)) << 32) | static_cast<std::uint32_t>(b);
}

// Versión 1 de la generación. Si se cambia el algoritmo, agregar una versión nueva y dejar esta intacta.
TipoTile Superficie::generar(int x, int y) const
{
    (void)version;   // por ahora solo existe la versión 1

    // Zona de aterrizaje: 7x7 de pasto en el centro
    const int c = LADO / 2;
    if (std::abs(x - c) <= 3 && std::abs(y - c) <= 3) return TipoTile::Pasto;

    const int elevacion = ruido(semilla, x, y);
    if (elevacion < 100) return TipoTile::Agua;
    if (elevacion >= 160) return TipoTile::Roca;

    const int humedad = ruido(semilla ^ 0xA5A5A5A5u, x, y);
    return humedad < 120 ? TipoTile::Tierra : TipoTile::Pasto;
}

// Devuelve el chunk (cx, cy). Si no estaba cargado, lo genera (aplicando los cambios del jugador) y lo guarda en el caché.
Superficie::Chunk& Superficie::chunkDe(int cx, int cy) const
{
    const std::uint64_t k = clave(cx, cy);
    auto it = chunks.find(k);
    if (it != chunks.end()) return it->second;

    Chunk& chunk = chunks[k];   // las referencias a elementos de unordered_map siguen válidas al crecer
    for (int ly = 0; ly < TAM_CHUNK; ly++)
    {
        for (int lx = 0; lx < TAM_CHUNK; lx++)
        {
            const int x = cx * TAM_CHUNK + lx, y = cy * TAM_CHUNK + ly;
            TipoTile t = generar(x, y);
            if (!cambios.empty())
            {
                auto c = cambios.find(clave(x, y));
                if (c != cambios.end()) t = c->second;
            }
            chunk.tiles[ly * TAM_CHUNK + lx] = t;
        }
    }
    return chunk;
}

// Verifica que la celda esté dentro de los límites del mundo
bool Superficie::enLimites(Celda c) const
{
    return c.x >= 0 && c.y >= 0 && c.x < LADO && c.y < LADO;
}

// Devuelve el tipo de tile contenido en la celda
TipoTile Superficie::tipoEn(Celda c) const
{
    return chunkDe(c.x / TAM_CHUNK, c.y / TAM_CHUNK).tiles[(c.y % TAM_CHUNK) * TAM_CHUNK + (c.x % TAM_CHUNK)];
}

// True si la celda está dentro del planeta y su tile es transitable (Pasto y Tierra; no Agua ni Roca).
// Qué tile es transitable lo dice la tabla de DefTile, no este código.
bool Superficie::esAccesible(Celda c) const
{
    return enLimites(c) && def(tipoEn(c)).transitable;
}

// Determina la celda inicial del mapa.
Celda Superficie::celdaInicial() const
{
    return Celda{LADO / 2, LADO / 2};
}

// Si la celda no es accesible, busca una cercana que lo sea.
Celda Superficie::ajustar(Celda c) const
{
    if (esAccesible(c)) return c;

    // Anillos cada vez más grandes alrededor de c, hasta encontrar un lugar pisable
    for (int r = 1; r <= 64; r++)
    {
        for (int dy = -r; dy <= r; dy++)
        {
            for (int dx = -r; dx <= r; dx++)
            {
                if (std::max(std::abs(dx), std::abs(dy)) != r) continue;
                const Celda v{c.x + dx, c.y + dy};
                if (esAccesible(v)) return v;
            }
        }
    }
    return celdaInicial();
}

// Carga y descarga chunks nuevos/viejos si el jugador cambia de chunk.
void Superficie::actualizar(Celda jugador)
{
    if (!enLimites(jugador)) return;

    const int cx = jugador.x / TAM_CHUNK, cy = jugador.y / TAM_CHUNK;
    if (cx == ultimoChunkX && cy == ultimoChunkY) return;   // sigue en el mismo chunk: nada que hacer
    ultimoChunkX = cx;
    ultimoChunkY = cy;

    constexpr int N = LADO / TAM_CHUNK;
    for (int dy = -RADIO_CHUNKS; dy <= RADIO_CHUNKS; dy++)
        for (int dx = -RADIO_CHUNKS; dx <= RADIO_CHUNKS; dx++)
            if (cx + dx >= 0 && cy + dy >= 0 && cx + dx < N && cy + dy < N)
            {
                chunkDe(cx + dx, cy + dy); // Precarga el chunk
            }

    // Descartar los lejanos. Lo que el jugador cambió no se pierde: está en 'cambios'.
    for (auto it = chunks.begin(); it != chunks.end();)
    {
        const int ex = static_cast<int>(static_cast<std::uint32_t>(it->first >> 32));
        const int ey = static_cast<int>(static_cast<std::uint32_t>(it->first & 0xFFFFFFFFu));
        if (std::abs(ex - cx) > RADIO_CHUNKS + 1 || std::abs(ey - cy) > RADIO_CHUNKS + 1)
            it = chunks.erase(it);
        else
            ++it;
    }
}

// Almacena y actualiza cambios en una celda.
// Devuelve False si la celda no está en los límites o si el tipo no es de superficie.
bool Superficie::modificar(Celda c, TipoTile nuevo)
{
    if (!enLimites(c)) return false;
    if (def(nuevo).ambito != Ambito::Superficie) return false;

    // Si vuelve a ser igual al terreno original, ya no hay nada que recordar
    if (generar(c.x, c.y) == nuevo) cambios.erase(clave(c.x, c.y));
    else cambios[clave(c.x, c.y)] = nuevo;

    auto it = chunks.find(clave(c.x / TAM_CHUNK, c.y / TAM_CHUNK));
    if (it != chunks.end())
        it->second.tiles[(c.y % TAM_CHUNK) * TAM_CHUNK + (c.x % TAM_CHUNK)] = nuevo;

    return true;
}

// Devuelve una lista con los cambios realizados.
std::vector<CambioTile> Superficie::getCambios() const
{
    std::vector<CambioTile> lista;
    lista.reserve(cambios.size());
    for (const auto& par : cambios)
    {
        const int x = static_cast<int>(static_cast<std::uint32_t>(par.first >> 32));
        const int y = static_cast<int>(static_cast<std::uint32_t>(par.first & 0xFFFFFFFFu));
        lista.push_back(CambioTile{Celda{x, y}, par.second});
    }
    std::sort(lista.begin(), lista.end(), [](const CambioTile& a, const CambioTile& b)
    {
        return a.celda.y != b.celda.y ? a.celda.y < b.celda.y : a.celda.x < b.celda.x;
    });
    return lista;
}

unsigned char Superficie::mascaraEn(Celda c) const
{
    const TipoTile t = tipoEn(c);
    auto conecta = [&](int dx, int dy) {
        const Celda v{c.x + dx, c.y + dy};
        return enLimites(v) && seConectan(t, tipoEn(v));
    };
    return mascara4(conecta(0, -1), conecta(1, 0), conecta(0, 1), conecta(-1, 0));   // N, E, S, O
}

// Dibuja la superficie del planeta (solo lo que entra en 'vista').
void Superficie::dibujar(Rectangle vista, const AtlasTiles* atlas) const
{
    const int x0 = std::max(0, (int)std::floor(vista.x / TAM_TILE));
    const int y0 = std::max(0, (int)std::floor(vista.y / TAM_TILE));
    const int x1 = std::min(LADO - 1, (int)std::floor((vista.x + vista.width) / TAM_TILE));
    const int y1 = std::min(LADO - 1, (int)std::floor((vista.y + vista.height) / TAM_TILE));

    for (int y = y0; y <= y1; y++)
        for (int x = x0; x <= x1; x++)
        {
            const unsigned char mascara = mascaraEn(Celda{x, y});
            const TipoTile tileActual = tipoEn(Celda{x, y});

            dibujarTile(tileActual, x * TAM_TILE, y * TAM_TILE, atlas, mascara);
        }
}