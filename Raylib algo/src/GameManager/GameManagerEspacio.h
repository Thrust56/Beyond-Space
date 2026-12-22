#pragma once
#include "GameManager.h"
#include "../Estado/EstadoPartida.h"
#include "../Mundo/Mundo.h"
#include "../Nave/Nave.h"
#include "../Movimiento/MovimientoNave.h"
#include "../Boton/BotonInteraccion.h"

class GameManagerEspacio : public GameManager
{
private:
    // El orden importa: movimiento usa nave, y todo se arma a partir de estado
    EstadoPartida estado;
    Mundo mundo;
    Nave nave;
    MovimientoNave movimiento;
    Camera2D camara;

    Boton aterrizar;
    int planetaBajo = -1;     // índice del planeta sobre el que está la nave, o -1

    void guardarEstadoNave();   // copia al estado lo que cambió durante el vuelo

public:
    explicit GameManagerEspacio(EstadoPartida e);

    std::unique_ptr<GameManager> actualizar() override;
    void dibujar(const TextureManager& texturas) const override;
};