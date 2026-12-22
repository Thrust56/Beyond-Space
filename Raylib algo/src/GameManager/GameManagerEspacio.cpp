#include "GameManagerEspacio.h"

#include <cmath>
#include <random>
#include <string>

#include "GameManagerMenu.h"
#include "GameManagerNave.h"
#include "GameManagerPlaneta.h"
#include "../Estado/Guardado.h"
#include "../Mundo/Semilla.h"

GameManagerEspacio::GameManagerEspacio(EstadoPartida e)
    : estado(std::move(e)),
      mundo(estado.semilla),
      nave(estado.datosNave),
      movimiento(nave, estado.posNave, estado.anguloNave),
      camara{},
      aterrizar(crearBotonInteraccion(ScreenWidth, ScreenHeight))
{
    camara.offset = Vector2{ScreenWidth / 2, ScreenHeight / 2};
    camara.zoom = 1.0f;
    camara.target = movimiento.getPosicion();
}

void GameManagerEspacio::guardarEstadoNave()
{
    estado.posNave = movimiento.getPosicion();
    estado.anguloNave = movimiento.getAngulo();
    estado.datosNave = nave.getDatos();   // por si se mejoró durante la partida
}

std::unique_ptr<GameManager> GameManagerEspacio::actualizar()
{
    movimiento.actualizar(GetFrameTime());
    camara.target = movimiento.getPosicion();
    planetaBajo = mundo.planetaBajo(movimiento.getPosicion());

    // Aterrizar: sobre un planeta y despacio. Si va muy rápido el botón aparece, pero deshabilitado.
    bool aterrizando = false;
    if (planetaBajo >= 0)
    {
        const bool despacio = movimiento.rapidez() <= nave.velocidadAterrizajeMax();
        aterrizar.setTexto(despacio ? "Aterrizar [E]" : "Demasiado rapido: frena (S)");
        aterrizar.setHabilitado(despacio);
        aterrizando = aterrizar.actualizar();
    }

    if (aterrizando)
    {
        // El lugar de aterrizaje es al azar (más adelante: o un pad construido)
        std::mt19937 azar{std::random_device{}()};
        constexpr int MARGEN = 64;
        const int rango = Superficie::LADO - 2 * MARGEN;

        guardarEstadoNave();
        estado.ubicacion = Ubicacion::Planeta;
        estado.planetaActual = planetaBajo;
        estado.naveAterrizada = true;
        estado.posSuperficie = Celda{MARGEN + (int)(azar() % rango), MARGEN + (int)(azar() % rango)};
        estado.celdaAterrizaje = Celda{-1, -1};   // la escena del planeta lo define al elegir una celda pisable
        Guardado::guardar(estado);
        return std::make_unique<GameManagerPlaneta>(estado);
    }

    // Entrar al interior de la nave
    if (IsKeyPressed(KEY_I))
    {
        guardarEstadoNave();
        estado.ubicacion = Ubicacion::Nave;
        Guardado::guardar(estado);
        return std::make_unique<GameManagerNave>(estado);
    }

    if (IsKeyPressed(KEY_ESCAPE))
    {
        guardarEstadoNave();
        estado.ubicacion = Ubicacion::Espacio;
        Guardado::guardar(estado);
        return std::make_unique<GameManagerMenu>();
    }

    return nullptr;
}

namespace
{
    // Estrellas: una por cuadrito de 160 px, en un lugar fijo dentro de él (sin guardar nada)
    void dibujarEstrellas(Vector2 centro, float mitadAncho, float mitadAlto)
    {
        constexpr int CELDA = 160;
        const int x0 = (int)std::floor((centro.x - mitadAncho) / CELDA), x1 = (int)std::floor((centro.x + mitadAncho) / CELDA);
        const int y0 = (int)std::floor((centro.y - mitadAlto) / CELDA), y1 = (int)std::floor((centro.y + mitadAlto) / CELDA);

        for (int cy = y0; cy <= y1; cy++)
        {
            for (int cx = x0; cx <= x1; cx++)
            {
                const unsigned int h = hashCelda(7u, cx, cy);
                const int px = cx * CELDA + (int)(h % CELDA);
                const int py = cy * CELDA + (int)((h >> 8) % CELDA);
                const unsigned char brillo = (unsigned char)(120 + ((h >> 16) % 136));
                DrawRectangle(px, py, 2, 2, Color{brillo, brillo, brillo, 255});
            }
        }
    }
}

void GameManagerEspacio::dibujar(const TextureManager& texturas) const
{
    ClearBackground(Color{5, 6, 15, 255});

    BeginMode2D(camara);
    dibujarEstrellas(camara.target, ScreenWidth / 2 / camara.zoom, ScreenHeight / 2 / camara.zoom);
    mundo.dibujar(movimiento.getPosicion());
    nave.dibujar(movimiento.getPosicion(), movimiento.getAngulo());
    EndMode2D();

    const std::string vel = "Velocidad: " + std::to_string((int)movimiento.rapidez());
    DrawText(vel.c_str(), 20, 20, 20, WHITE);
    DrawText("W: acelerar   S: frenar   A/D: girar   I: interior   ESC: guardar y salir", 20, 48, 16, GRAY);

    if (planetaBajo >= 0) aterrizar.dibujar();
}