#pragma once

// Lo que se guarda de la nave: sus mejoras. Las estadísticas se calculan a partir de esto.
struct DatosNave
{
    int nivelMotor = 0;      // más velocidad máxima y aceleración
    int nivelManiobra = 0;   // más velocidad de giro
};