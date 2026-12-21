#pragma once
#include <vector>

#include "Boton.h"

// Un menú de botones que se maneja con el mouse o con el teclado:
//   - flechas arriba/abajo cambian el botón seleccionado (saltea los deshabilitados y da la vuelta)
//   - Enter activa el seleccionado
//   - mover el mouse sobre un botón lo selecciona; clic lo activa
class ListaBotones
{
private:
    std::vector<Boton> botones;
    int seleccionado = -1;

    void corregirSeleccion();       // que el seleccionado exista y esté habilitado
    void mover(int sentido);        // +1 abajo, -1 arriba

public:
    // Devuelve la posición del botón, para poder consultarlo o cambiarlo después con get()
    int agregar(Boton b);
    void limpiar();

    // Ojo: la referencia deja de valer si se agregan botones o se limpia la lista
    Boton& get(int i) { return botones[i]; }
    int cantidad() const { return (int)botones.size(); }
    int getSeleccionado() const { return seleccionado; }

    // Acomoda todos en columna: el primero en 'primero' y cada siguiente debajo, con la separación dada
    void distribuirVertical(Rectangle primero, float separacion);

    // Es seguro que una acción llame a limpiar() o reconstruya la lista:
    // la acción se ejecuta al final y la lista no se vuelve a tocar después.
    void actualizar();
    void dibujar() const;
};