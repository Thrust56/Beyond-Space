#pragma once
#include "GameManager.h"
#include "../Estado/EstadoPartida.h"
#include "../Movimiento/MovimientoInteriorNave.h"
#include "../Nave/InteriorNave.h"
#include "../Boton/BotonInteraccion.h"

class GameManagerNave : public GameManager
{
private:
    enum class Cerca { Nada, Puerta, Cabina };

    // El orden importa: movimiento usa interior, y todo se arma a partir de estado
    EstadoPartida estado;
    InteriorNave interior;
    MovimientoInteriorNave movimiento;
    Camera2D camara;

    Cerca cerca = Cerca::Nada;      // con qué puede interactuar ahora el jugador
    Boton interactuar;              // el botón de la puerta / la cabina (cambia de texto según lo que haya cerca)

    void guardar();                  // pasa los cambios del interior al estado y escribe el archivo
    bool puertaHabilitada() const { return estado.naveAterrizada; }

public:
    explicit GameManagerNave(EstadoPartida e);

    std::unique_ptr<GameManager> actualizar() override;
    void dibujar(const TextureManager& texturas) const override;
};