#pragma once
#include <memory>
#include <string>
#include <vector>

#include "GameManager.h"
#include "../Estado/EstadoPartida.h"
#include "../Boton/Boton.h"

class GameManagerMenuPartida : public GameManager
{
private:
    std::vector<EstadoPartida> partidas;   // las más nuevas primero
    std::vector<Boton> botones;

    // Los botones no devuelven nada: sus acciones solo dejan anotado qué hacer.
    // actualizar() lo ejecuta DESPUÉS de recorrer los botones, porque reconstruir
    // el vector mientras se ejecuta la acción de uno de sus botones sería un error.
    std::unique_ptr<GameManager> siguiente;
    int idAEliminar = -1;
    int idConfirmar = -1;     // partida a la que ya se le hizo un primer clic en "Eliminar"
    std::string mensajeError;

    void construirBotones();

public:
    GameManagerMenuPartida();

    std::unique_ptr<GameManager> actualizar() override;
    void dibujar(const TextureManager& texturas) const override;
};