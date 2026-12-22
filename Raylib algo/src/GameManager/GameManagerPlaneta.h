#pragma once
#include "GameManager.h"
#include "../Estado/EstadoPartida.h"
#include "../Movimiento/MovimientoSuperficie.h"
#include "../Mundo/Superficie.h"
#include "../Boton/BotonInteraccion.h"

class GameManagerPlaneta : public GameManager
{
private:
    // El orden importa: movimiento usa superficie, y superficie usa estado
    EstadoPartida estado;
    Superficie superficie;
    MovimientoSuperficie movimiento;
    Camera2D camara;
    Boton entrarNave;

    bool cercaDeLaNave() const;
    void guardarEstado();     // copia al estado lo que cambió durante la visita

public:
    explicit GameManagerPlaneta(EstadoPartida e);

    std::unique_ptr<GameManager> actualizar() override;
    void dibujar(const TextureManager& texturas) const override;
};