#pragma once
#include <vector>
#include <raylib.h>

#include "../Tile/DefTile.h"

// Interior de la nave visto de costado: una grilla de tiles.
// Se arma con una plantilla fija (la "base") y encima se aplican los cambios que guardó el jugador
// (construcción y decoración). Solo los cambios van al archivo de guardado, no la grilla entera.
//
// El jugador camina de lado; la puerta (para salir al planeta) y la cabina (para pilotar)
// son zonas fijas de interacción, y no se puede construir encima de ellas.
class InteriorNave
{
private:
    int ancho;
    int alto;
    std::vector<TipoTile> base;     // la plantilla
    std::vector<TipoTile> actual;   // la plantilla + los cambios
    Rectangle puerta;               // en píxeles del mundo
    Rectangle cabina;

    bool enLimites(Celda c) const;
    bool ocupadaPorInteraccion(Celda c) const;   // ¿pisa la puerta o la cabina?

public:
    explicit InteriorNave(const std::vector<CambioTile>& cambios);

    // Fuera de los límites cuenta como sólido: el jugador nunca se sale del mapa
    bool esSolido(int x, int y) const;
    TipoTile tipoEn(Celda c) const;          // fuera de los límites: Pared

    // Construcción: false si la celda está fuera, si el tipo no es de nave, o si es la puerta o la cabina
    bool modificar(Celda c, TipoTile nuevo);

    // Lo que difiere de la plantilla, ordenado (para guardar). Volver al valor original borra el cambio.
    std::vector<CambioTile> getCambios() const;

    Rectangle getPuerta() const { return puerta; }
    Rectangle getCabina() const { return cabina; }

    // Dónde aparece el jugador (los pies, sobre el piso)
    Vector2 puntoInicio() const;    // al empezar una partida
    Vector2 salidaPuerta() const;   // al volver a entrar desde el planeta: junto a la puerta

    // puertaHabilitada: verde si se puede salir (nave aterrizada), gris si no
    void dibujar(bool puertaHabilitada) const;
};