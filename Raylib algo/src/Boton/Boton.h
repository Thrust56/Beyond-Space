#pragma once
#include <functional>
#include <raylib.h>
#include <string>

// Cómo se ve un botón. Hoy son colores; mañana, un sprite.
// Si 'textura' no es nula, se usa una tira horizontal de 3 cuadros iguales:
//   [ normal | resaltado | deshabilitado ]
// La textura la maneja otro (el botón solo guarda el puntero y no la libera).
struct EstiloBoton
{
    Color normal = BLUE;
    Color resaltado = SKYBLUE;
    Color deshabilitado = Color{70, 75, 85, 255};
    Color texto = WHITE;
    Color textoDeshabilitado = GRAY;
    int tamTexto = 40;
    const Texture2D* textura = nullptr;
};

// Un botón suelto. Sirve igual para un menú, para "Entrar a la nave" sobre el juego o para lo que venga.
// No sabe nada de escenas: o ejecuta una acción, o le avisa a quien lo usa que fue activado.
class Boton
{
public:
    using Accion = std::function<void()>;

private:
    Rectangle rect;
    std::string texto;
    Accion accion;
    EstiloBoton estilo;
    bool habilitado = true;
    int atajo = 0;              // tecla que lo activa (0 = ninguna)

public:
    Boton(Rectangle rect, Color color, const std::string& texto, Accion accion = nullptr);   // la forma que ya usabas
    Boton(Rectangle rect, const std::string& texto, Accion accion = nullptr);
    virtual ~Boton() = default;

    // --- Configuración (se puede cambiar en cualquier momento, por ejemplo el texto según el contexto)
    void setTexto(const std::string& t) { texto = t; }
    void setRect(Rectangle r) { rect = r; }
    void setHabilitado(bool h) { habilitado = h; }
    void setAtajo(int tecla) { atajo = tecla; }
    void setEstilo(const EstiloBoton& e) { estilo = e; }

    Rectangle getRect() const { return rect; }
    const std::string& getTexto() const { return texto; }
    bool estaHabilitado() const { return habilitado; }
    bool contieneMouse() const;

    // --- Uso
    // Ejecuta la acción (si hay y si está habilitado). Lo usan las listas al apretar Enter.
    void activar() const;

    // Para un botón suelto: clic sobre él o su atajo. Devuelve true si se activó en este cuadro.
    // Así la escena puede hacer:  if (boton.actualizar()) { ...cambiar de escena... }
    virtual bool actualizar();

    // resaltado = "el cursor o el teclado están sobre él"
    void dibujar(bool resaltado) const;
    void dibujar() const { dibujar(contieneMouse()); }   // botón suelto: se resalta con el mouse
};