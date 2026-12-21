#pragma once
#include <map>
#include <string>
#include <vector>
#include <raylib.h>

#include "../Tile/Celda.h"
#include "../Tile/Tile.h"
#include "../Nave/DatosNave.h"

enum class Ubicacion { Nave, Espacio, Planeta };

// Solo datos: se copia, se guarda en un vector y se escribe en un archivo.
// Cada escena crea sus objetos (Mundo, Superficie, Nave, movimientos) a partir de esto.
struct EstadoPartida
{
    int id = 0;
    std::string nombre = "Partida";
    unsigned int semilla = 0;                       // semilla del universo: genera planetas y superficies
    int versionGeneracion = VERSION_GENERACION;     // con qué versión del algoritmo se creó esta partida

    Ubicacion ubicacion = Ubicacion::Nave;          // las partidas nuevas empiezan dentro de la nave
    int planetaActual = -1;                         // índice del planeta si ubicacion == Planeta

    bool naveAterrizada = false;                    // true mientras la nave está posada en un planeta
    Vector2 posNave{0, 0};                          // posición de la nave en el espacio
    float anguloNave = 0;
    DatosNave datosNave;                            // mejoras de la nave

    Celda posSuperficie{0, 0};                      // última celda pisada en la superficie
    Celda celdaAterrizaje{-1, -1};                  // dónde quedó la nave en el planeta; (-1,-1) = aún sin definir

    // Lo que el jugador construyó o cambió, por planeta (clave: índice del planeta)
    std::map<int, std::vector<CambioTile>> cambiosPorPlaneta;

    std::vector<CambioTile> cambiosDe(int planeta) const
    {
        auto it = cambiosPorPlaneta.find(planeta);
        return it == cambiosPorPlaneta.end() ? std::vector<CambioTile>{} : it->second;
    }

    // Lo que el jugador construyó o decoró dentro de la nave (clave: qué nave; por ahora solo existe la 0)
    std::map<int, std::vector<CambioTile>> cambiosNave;

    std::vector<CambioTile> cambiosDeNave(int nave = 0) const
    {
        auto it = cambiosNave.find(nave);
        return it == cambiosNave.end() ? std::vector<CambioTile>{} : it->second;
    }
};