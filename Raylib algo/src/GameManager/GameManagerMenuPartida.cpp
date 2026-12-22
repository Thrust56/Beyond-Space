#include "GameManagerMenuPartida.h"

#include <algorithm>

#include "GameManagerMenu.h"
#include "GameManagerNave.h"
#include "GameManagerEspacio.h"
#include "GameManagerPlaneta.h"
#include "../Estado/Guardado.h"

namespace
{
    constexpr int MAX_VISIBLES = 6;
    constexpr float ANCHO_TOTAL = 500;
    constexpr float ANCHO_ELIMINAR = 130;
    constexpr float SEPARACION_X = 10;
    constexpr float ALTO = 60;
    constexpr float SEPARACION_Y = 12;
    constexpr float Y_NUEVA = 50;
    constexpr float Y_FILAS = 140;
    constexpr float Y_VOLVER = 620;

    // Elige la escena según dónde se guardó la partida.
    // Si algún día la carga tarda (generar la superficie, cargar texturas), acá se
    // devuelve un GameManagerCarga que reciba el estado y haga lo mismo.
    std::unique_ptr<GameManager> escenaPara(const EstadoPartida& estado)
    {
        switch (estado.ubicacion)
        {
        case Ubicacion::Espacio: return std::make_unique<GameManagerEspacio>(estado);
        case Ubicacion::Planeta: return std::make_unique<GameManagerPlaneta>(estado);
        case Ubicacion::Nave:
        default:                 return std::make_unique<GameManagerNave>(estado);
        }
    }
}

GameManagerMenuPartida::GameManagerMenuPartida()
    : partidas(Guardado::cargarTodas())
{
    std::reverse(partidas.begin(), partidas.end());
    construirBotones();
}

void GameManagerMenuPartida::construirBotones()
{
    botones.clear();
    const float x = (ScreenWidth - ANCHO_TOTAL) / 2;

    botones.emplace_back(Rectangle{x, Y_NUEVA, ANCHO_TOTAL, ALTO}, BLUE, "Nueva partida",
        [this]
        {
            EstadoPartida nueva;
            if (Guardado::crearNueva(nueva))
                siguiente = escenaPara(nueva);
            else
                mensajeError = "No se pudo crear la partida (no se pudo escribir en la carpeta saves)";
        });

    const int visibles = std::min<int>(MAX_VISIBLES, (int)partidas.size());
    for (int i = 0; i < visibles; i++)
    {
        const EstadoPartida& p = partidas[i];
        const float y = Y_FILAS + i * (ALTO + SEPARACION_Y);
        const float anchoAcceder = ANCHO_TOTAL - ANCHO_ELIMINAR - SEPARACION_X;

        // La acción guarda una copia del estado: no depende de que el vector siga igual
        botones.emplace_back(Rectangle{x, y, anchoAcceder, ALTO}, BLUE, p.nombre,
            [this, copia = p] { siguiente = escenaPara(copia); });

        // Eliminar pide confirmación: el primer clic cambia el texto, el segundo borra
        const bool confirmando = (idConfirmar == p.id);
        botones.emplace_back(Rectangle{x + anchoAcceder + SEPARACION_X, y, ANCHO_ELIMINAR, ALTO},
            BLUE, confirmando ? "Confirmar" : "Eliminar",
            [this, id = p.id, confirmando]
            {
                if (confirmando) idAEliminar = id;
                else idConfirmar = id;
            });
    }

    botones.emplace_back(Rectangle{x, Y_VOLVER, ANCHO_TOTAL, ALTO}, BLUE, "Volver",
        [this] { siguiente = std::make_unique<GameManagerMenu>(); });
}

std::unique_ptr<GameManager> GameManagerMenuPartida::actualizar()
{
    const int confirmarAntes = idConfirmar;

    for (Boton& b : botones) b.actualizar();   // las acciones solo anotan qué hacer

    if (siguiente) return std::move(siguiente);

    if (idAEliminar != -1)
    {
        if (!Guardado::borrar(idAEliminar))
        {
            mensajeError = "No se pudo eliminar la partida";
        }
        else
        {
            partidas.erase(std::remove_if(partidas.begin(), partidas.end(),
                [this](const EstadoPartida& p) { return p.id == idAEliminar; }), partidas.end());
            idAEliminar = -1;
            idConfirmar = -1;
            construirBotones();
        }
    }
    else if (idConfirmar != confirmarAntes)
    {
        construirBotones();   // para que el botón muestre "Confirmar"
    }

    return nullptr;
}

void GameManagerMenuPartida::dibujar(const TextureManager& texturas) const
{
    ClearBackground(BLACK);

    for (const Boton& b : botones) b.dibujar();

    const int x = (int)(ScreenWidth - ANCHO_TOTAL) / 2;

    if (partidas.empty())
        DrawText("Todavia no hay partidas guardadas", x, (int)Y_FILAS, 24, GRAY);
    else if ((int)partidas.size() > MAX_VISIBLES)
    {
        const std::string resto = "+" + std::to_string(partidas.size() - MAX_VISIBLES) + " partidas mas";
        DrawText(resto.c_str(), x, (int)(Y_FILAS + MAX_VISIBLES * (ALTO + SEPARACION_Y)), 20, GRAY);
    }

    if (!mensajeError.empty())
        DrawText(mensajeError.c_str(), 20, (int)ScreenHeight - 30, 20, RED);
}