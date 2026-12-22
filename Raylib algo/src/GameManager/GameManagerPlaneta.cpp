#include "GameManagerPlaneta.h"

#include <algorithm>
#include <cstdlib>

#include "GameManagerMenu.h"
#include "GameManagerNave.h"
#include "../Estado/Guardado.h"
#include "../Texturas/TextureManager.h"

GameManagerPlaneta::GameManagerPlaneta(EstadoPartida e)
    : estado(std::move(e)),
      superficie(estado.semilla, estado.planetaActual, estado.versionGeneracion, estado.cambiosDe(estado.planetaActual)),
      movimiento(superficie, superficie.ajustar(estado.posSuperficie)),   // la celda pisable más cercana a la guardada
      camara{},
      entrarNave(crearBotonInteraccion(ScreenWidth, ScreenHeight))
{
    estado.naveAterrizada = true;   // si estamos en un planeta, la nave está posada (también en partidas viejas)

    // Aterrizaje nuevo: la nave queda donde se empieza
    if (estado.celdaAterrizaje.x < 0) estado.celdaAterrizaje = movimiento.getCelda();

    superficie.actualizar(movimiento.getCelda());

    camara.offset = Vector2{ScreenWidth / 2, ScreenHeight / 2};
    camara.zoom = 1.3f;
    camara.target = movimiento.getPosicion();
    entrarNave.setTexto("Entrar a la nave [E]");
}

bool GameManagerPlaneta::cercaDeLaNave() const
{
    const Celda c = movimiento.getCelda();
    return std::max(std::abs(c.x - estado.celdaAterrizaje.x), std::abs(c.y - estado.celdaAterrizaje.y)) <= 1;
}

void GameManagerPlaneta::guardarEstado()
{
    estado.posSuperficie = movimiento.getCelda();

    const std::vector<CambioTile> cambios = superficie.getCambios();
    if (cambios.empty()) estado.cambiosPorPlaneta.erase(estado.planetaActual);
    else estado.cambiosPorPlaneta[estado.planetaActual] = cambios;
}

std::unique_ptr<GameManager> GameManagerPlaneta::actualizar()
{
    movimiento.actualizar(GetFrameTime());
    superficie.actualizar(movimiento.getCelda());   // genera lo nuevo y descarta lo lejano
    camara.target = movimiento.getPosicion();

    // Entrar a la nave: junto a ella. Desde adentro se puede volver a salir o pilotar (despegar).
    if (cercaDeLaNave() && entrarNave.actualizar())
    {
        guardarEstado();
        estado.ubicacion = Ubicacion::Nave;
        Guardado::guardar(estado);
        return std::make_unique<GameManagerNave>(estado);
    }

    if (IsKeyPressed(KEY_ESCAPE))
    {
        guardarEstado();
        estado.ubicacion = Ubicacion::Planeta;
        Guardado::guardar(estado);
        return std::make_unique<GameManagerMenu>();
    }

    return nullptr;
}

void GameManagerPlaneta::dibujar(const TextureManager& texturas) const
{
    ClearBackground(BLACK);

    // El rectángulo del mundo que se ve en pantalla, para dibujar solo esos tiles
    const Vector2 a = GetScreenToWorld2D(Vector2{0, 0}, camara);
    const Vector2 b = GetScreenToWorld2D(Vector2{ScreenWidth, ScreenHeight}, camara);

    BeginMode2D(camara);
    superficie.dibujar(Rectangle{a.x, a.y, b.x - a.x, b.y - a.y}, texturas.getAltas());

    // La nave aterrizada (provisorio)
    DrawRectangle(estado.celdaAterrizaje.x * TAM_TILE + 4, estado.celdaAterrizaje.y * TAM_TILE + 4,
                  TAM_TILE - 8, TAM_TILE - 8, SKYBLUE);

    // Jugador provisorio: un cuadrado en la posición visual
    const Vector2 p = movimiento.getPosicion();
    DrawRectangle((int)p.x - 10, (int)p.y - 10, 20, 20, YELLOW);
    EndMode2D();

    DrawText("WASD: mover   ESC: guardar y salir", 20, 20, 20, WHITE);
    if (cercaDeLaNave()) entrarNave.dibujar();
}