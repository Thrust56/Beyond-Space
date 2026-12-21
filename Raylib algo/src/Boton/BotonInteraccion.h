#pragma once
#include "../Boton/Boton.h"

// El botón de las cosas interactuables dentro del juego (aterrizar, entrar a la nave, pilotar...):
// abajo al centro de la pantalla, más chico que el de los menús y con una tecla de atajo.
// Todas las escenas usan este, así después cambiar el diseño se hace en un solo lugar.
inline Boton crearBotonInteraccion(float anchoPantalla, float altoPantalla, int atajo = KEY_E)
{
    Boton b(Rectangle{anchoPantalla / 2 - 180, altoPantalla - 110, 
        360, 50}, "", nullptr);

    EstiloBoton e;
    e.tamTexto = 22;
    b.setEstilo(e);
    b.setAtajo(atajo);
    return b;
}