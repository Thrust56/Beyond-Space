#include "GameManagerNave.h"

#include "GameManagerEspacio.h"
#include "GameManagerMenu.h"
#include "GameManagerPlaneta.h"
#include "../Estado/Guardado.h"
#include "../Texturas/TextureManager.h"

namespace
{
    constexpr float ALCANCE = 24.0f;   // a qué distancia (px) de la puerta o la cabina aparece el botón

    // La zona de interacción es el objeto agrandado: así "estar cerca" alcanza
    Rectangle agrandar(Rectangle r, float margen)
    {
        return Rectangle{r.x - margen, r.y - margen, r.width + 2 * margen, r.height + 2 * margen};
    }
}

GameManagerNave::GameManagerNave(EstadoPartida e)
    : estado(std::move(e)),
      interior(estado.cambiosDeNave()),
      // Si volvemos del planeta, aparecemos junto a la puerta; si no, en el punto de inicio
      movimiento(interior, estado.naveAterrizada ? interior.salidaPuerta() : interior.puntoInicio()),
      camara{},
      interactuar(crearBotonInteraccion(ScreenWidth, ScreenHeight))
{
    camara.offset = Vector2{ScreenWidth / 2, ScreenHeight / 2};
    camara.zoom = 2.0f;
    camara.target = movimiento.getPosicion();
}

void GameManagerNave::guardar()
{
    const std::vector<CambioTile> cambios = interior.getCambios();
    if (cambios.empty()) estado.cambiosNave.erase(0);
    else estado.cambiosNave[0] = cambios;
    Guardado::guardar(estado);
}

std::unique_ptr<GameManager> GameManagerNave::actualizar()
{
    movimiento.actualizar(GetFrameTime());
    camara.target = movimiento.getPosicion();

    // ¿Qué hay cerca?
    const Rectangle jugador = movimiento.getCaja();
    if (CheckCollisionRecs(jugador, agrandar(interior.getPuerta(), ALCANCE)))      cerca = Cerca::Puerta;
    else if (CheckCollisionRecs(jugador, agrandar(interior.getCabina(), ALCANCE))) cerca = Cerca::Cabina;
    else                                                                            cerca = Cerca::Nada;

    if (cerca != Cerca::Nada)
    {
        // El botón dice y permite según lo que haya cerca. Deshabilitado, ni el clic ni la tecla hacen nada.
        interactuar.setTexto(cerca == Cerca::Cabina ? "Pilotar la nave [E]"
                           : puertaHabilitada()     ? "Salir de la nave [E]"
                                                    : "Puerta bloqueada (nave en vuelo)");
        interactuar.setHabilitado(cerca == Cerca::Cabina || puertaHabilitada());
    }

    if (cerca != Cerca::Nada && interactuar.actualizar())
    {
        // Puerta: salir al planeta, solo si la nave aterrizó
        if (cerca == Cerca::Puerta && puertaHabilitada())
        {
            estado.ubicacion = Ubicacion::Planeta;
            if (estado.celdaAterrizaje.x >= 0) estado.posSuperficie = estado.celdaAterrizaje;   // sale junto a la nave
            guardar();
            return std::make_unique<GameManagerPlaneta>(estado);
        }

        // Cabina: pilotar, es decir, ir al espacio
        if (cerca == Cerca::Cabina)
        {
            if (estado.naveAterrizada)
            {
                // Aquí irá la transición de despegue (animación). Por ahora pasa directo al espacio.
                estado.naveAterrizada = false;
                estado.planetaActual = -1;   // ya no estamos en ningún planeta
            }
            estado.ubicacion = Ubicacion::Espacio;
            guardar();
            return std::make_unique<GameManagerEspacio>(estado);
        }
    }

    if (IsKeyPressed(KEY_ESCAPE))
    {
        estado.ubicacion = Ubicacion::Nave;
        guardar();
        return std::make_unique<GameManagerMenu>();
    }

    return nullptr;
}

void GameManagerNave::dibujar(const TextureManager& texturas) const
{
    ClearBackground(BLACK);

    BeginMode2D(camara);
    interior.dibujar(puertaHabilitada(), texturas.getAltas());
    DrawRectangleRec(movimiento.getCaja(), YELLOW);
    EndMode2D();

    // El botón se dibuja en pantalla, no en el mundo, así el clic no depende de la cámara
    if (cerca != Cerca::Nada) interactuar.dibujar();
}