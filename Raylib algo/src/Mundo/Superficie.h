#pragma once
#include <cstdint>
#include <unordered_map>
#include <vector>
#include <raylib.h>

#include "../Tile/Celda.h"
#include "../Tile/DefTile.h"

// Superficie de un planeta: un terreno grande que se genera por pedazos (chunks) a medida que se explora.
// Cada tile es una función de (semilla, x, y), así que sale igual sin importar en qué orden se visite.
class Superficie
{
public:
    static constexpr int LADO = 1024;        // tiles por lado (el planeta mide LADO x LADO)
    static constexpr int TAM_CHUNK = 16;     // tiles por lado de cada chunk
    static constexpr int RADIO_CHUNKS = 2;   // chunks que se mantienen cargados alrededor del jugador

private:
    struct Chunk { TipoTile tiles[TAM_CHUNK * TAM_CHUNK]; };

    unsigned int semilla;
    int version;
    mutable std::unordered_map<std::uint64_t, Chunk> chunks;     // caché: se llena al consultar tiles
    std::unordered_map<std::uint64_t, TipoTile> cambios;         // lo que el jugador modificó
    int ultimoChunkX;
    int ultimoChunkY;

    static std::uint64_t clave(int a, int b);
    TipoTile generar(int x, int y) const;
    Chunk& chunkDe(int cx, int cy) const;

public:
    Superficie(unsigned int semillaMundo, int planeta, int version, const std::vector<CambioTile>& cambios);

    bool enLimites(Celda c) const;
    TipoTile tipoEn(Celda c) const;          // el llamador debe comprobar enLimites antes
    bool esAccesible(Celda c) const;         // dentro del planeta y con un tile transitable (según DefTile)

    Celda celdaInicial() const;              // el centro del planeta: siempre accesible
    Celda ajustar(Celda c) const;            // c si se puede pisar; si no, la celda accesible más cercana

    // Carga los chunks cercanos al jugador y descarta los lejanos. Llamar en cada frame.
    void actualizar(Celda jugador);

    // Construcción: cambia un tile y lo recuerda. Devuelve false si está fuera del planeta
    // o si el tipo no es de superficie (por ejemplo, una pared de nave).
    bool modificar(Celda c, TipoTile nuevo);
    std::vector<CambioTile> getCambios() const;   // ordenados, para guardar

    unsigned char mascaraEn(Celda c) const;
    void dibujar(Rectangle vista, const AtlasTiles* atlas) const;     // solo los tiles dentro de 'vista' (coordenadas del mundo)

    int chunksCargados() const { return (int)chunks.size(); }
};