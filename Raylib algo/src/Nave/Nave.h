#pragma once
#include <raylib.h>

#include "DatosNave.h"

// La nave: sus mejoras (y por lo tanto sus estadísticas de vuelo).
// El interior es aparte (InteriorNave): lo arma GameManagerNave desde el estado de la partida.
// La posición y la velocidad del vuelo las lleva MovimientoNave, que lee estas estadísticas.
class Nave
{
private:
    DatosNave datos;

public:
    explicit Nave(const DatosNave& datos);

    // Estadísticas: cambian al mejorar la nave
    float velocidadMax() const { return (IsKeyDown(KEY_LEFT_SHIFT) ? 1000.0f : 300.0f) + (60.0f * datos.nivelMotor); } // px/s
    float aceleracion() const { return (IsKeyDown(KEY_LEFT_SHIFT) ? 400.0f : 180.0f) + (40.0f * datos.nivelMotor); }           // px/s^2
    float velocidadGiro() const { return 2.5f + (0.4f * datos.nivelManiobra); }         // rad/s
    float velocidadAterrizajeMax() const { return 120.0f; }                           // px/s

    const DatosNave& getDatos() const { return datos; }
    void mejorarMotor() { datos.nivelMotor++; }
    void mejorarManiobra() { datos.nivelManiobra++; }

    // Dibujo provisorio: un triángulo apuntando hacia donde mira la nave
    void dibujar(Vector2 pos, float angulo) const;
};