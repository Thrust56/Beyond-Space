#pragma once
#include <vector>
#include "EstadoPartida.h"

// Guardado en disco: un archivo de texto por partida en la carpeta "saves/".
namespace Guardado
{
    // Escribe la partida en saves/partida_<id>.sav. Devuelve false si no pudo.
    bool guardar(const EstadoPartida& estado);

    // Lee un archivo. Devuelve false si no existe, está dañado o es de una versión más nueva.
    bool cargar(const std::string& ruta, EstadoPartida& salida);

    // Todas las partidas válidas de la carpeta, ordenadas por id.
    std::vector<EstadoPartida> cargarTodas();

    // Borra el archivo de la partida. Devuelve true si ya no existe (también si nunca existió).
    bool borrar(int id);

    // Crea una partida nueva (id libre, semilla al azar), la guarda y la devuelve en 'salida'.
    bool crearNueva(EstadoPartida& salida);
}