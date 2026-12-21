#include "Boton.h"

Boton::Boton(Rectangle rect, Color color, const std::string& texto, Accion accion)
    : Boton(rect, texto, std::move(accion))
{
    estilo.normal = color;
}

Boton::Boton(Rectangle rect, const std::string& texto, Accion accion)
    : rect(rect), texto(texto), accion(std::move(accion))
{
}

bool Boton::contieneMouse() const
{
    return CheckCollisionPointRec(GetMousePosition(), rect);
}

void Boton::activar() const
{
    if (!habilitado) return;

    // Se copia la acción antes de llamarla: si la acción destruye el botón o la lista que lo contiene,
    // la función que se está ejecutando sigue existiendo.
    const Accion copia = accion;
    if (copia) copia();
}

bool Boton::actualizar()
{
    if (!habilitado) return false;

    const bool clic = IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && contieneMouse();
    const bool tecla = atajo != 0 && IsKeyPressed(atajo);
    if (!clic && !tecla) return false;

    activar();
    return true;
}

void Boton::dibujar(bool resaltado) const
{
    const int cual = !habilitado ? 2 : (resaltado ? 1 : 0);   // 0 normal, 1 resaltado, 2 deshabilitado

    if (estilo.textura)
    {
        // Sprite: se recorta el cuadro que corresponde al estado
        const float cuadro = estilo.textura->width / 3.0f;
        const Rectangle origen{cuadro * cual, 0, cuadro, (float)estilo.textura->height};
        DrawTexturePro(*estilo.textura, origen, rect, Vector2{0, 0}, 0.0f, WHITE);
    }
    else
    {
        const Color colores[3] = {estilo.normal, estilo.resaltado, estilo.deshabilitado};
        DrawRectangleRec(rect, colores[cual]);
    }

    if (!texto.empty())
    {
        const int ancho = MeasureText(texto.c_str(), estilo.tamTexto);
        DrawText(texto.c_str(),
                 (int)(rect.x + (rect.width - ancho) / 2),
                 (int)(rect.y + (rect.height - estilo.tamTexto) / 2),
                 estilo.tamTexto, habilitado ? estilo.texto : estilo.textoDeshabilitado);
    }
}