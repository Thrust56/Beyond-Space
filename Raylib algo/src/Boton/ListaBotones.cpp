#include "ListaBotones.h"

int ListaBotones::agregar(Boton b)
{
    botones.push_back(std::move(b));
    return (int)botones.size() - 1;
}

void ListaBotones::limpiar()
{
    botones.clear();
    seleccionado = -1;
}

void ListaBotones::distribuirVertical(Rectangle primero, float separacion)
{
    for (size_t i = 0; i < botones.size(); i++)
    {
        Rectangle r = primero;
        r.y += i * (primero.height + separacion);
        botones[i].setRect(r);
    }
}

void ListaBotones::corregirSeleccion()
{
    const int n = (int)botones.size();
    if (seleccionado >= 0 && seleccionado < n && botones[seleccionado].estaHabilitado()) return;

    seleccionado = -1;
    for (int i = 0; i < n; i++)
    {
        if (botones[i].estaHabilitado()) { seleccionado = i; return; }
    }
}

void ListaBotones::mover(int sentido)
{
    const int n = (int)botones.size();
    for (int paso = 1; paso <= n; paso++)
    {
        const int i = ((seleccionado + sentido * paso) % n + n) % n;
        if (botones[i].estaHabilitado()) { seleccionado = i; return; }
    }
}

void ListaBotones::actualizar()
{
    if (botones.empty()) return;
    corregirSeleccion();
    if (seleccionado < 0) return;   // todos deshabilitados

    const int n = (int)botones.size();

    // Mouse: el que está bajo el cursor toma la selección, pero solo si el mouse se movió.
    // Así el cursor quieto sobre un botón no le gana a las flechas.
    const Vector2 delta = GetMouseDelta();
    if (delta.x != 0 || delta.y != 0)
    {
        for (int i = 0; i < n; i++)
            if (botones[i].estaHabilitado() && botones[i].contieneMouse()) seleccionado = i;
    }

    // Teclado
    if (IsKeyPressed(KEY_DOWN)) mover(+1);
    if (IsKeyPressed(KEY_UP)) mover(-1);

    // Qué activar
    int aActivar = -1;
    if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER))
    {
        aActivar = seleccionado;
    }
    else if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        for (int i = 0; i < n; i++)
            if (botones[i].estaHabilitado() && botones[i].contieneMouse()) aActivar = i;
    }

    // Siempre al final: la acción puede cambiar de escena o reconstruir esta lista
    if (aActivar >= 0)
    {
        seleccionado = aActivar;
        botones[aActivar].activar();
    }
}

void ListaBotones::dibujar() const
{
    for (int i = 0; i < (int)botones.size(); i++)
        botones[i].dibujar(i == seleccionado);
}