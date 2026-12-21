#pragma once
#include <raylib.h>

class Planeta
{
private:
    // No es dueño de la textura: quien la cargó (un gestor de texturas) la descarga.
    // Puede ser nullptr; en ese caso se dibuja un círculo de reemplazo.
    const Texture2D* sprite;

    Vector2 posicion;       // centro del planeta en el espacio
    float radio;            // radio en unidades del espacio; define sprite y zona de aterrizaje
    unsigned int semilla;   // genera siempre la misma superficie al aterrizar

    // A qué distancia de la nave (medida desde el centro) conviene dibujarlo
    static constexpr float DISTANCIA_VISIBLE = 3000.0f; //modificar despues

public:
    Planeta(const Texture2D* sprite, Vector2 posicion, float radio, unsigned int semilla);

    // true si la nave está sobre el planeta. Abrir la mini interfaz
    // (aterrizaje al azar o en un pad) le toca a GameManagerEspacio.
    bool puedeAterrizar(Vector2 posNave) const;

    // Dibuja el planeta solo si la nave está relativamente cerca
    void dibujar(Vector2 posNave) const;

    Vector2 getPosicion() const;
    float getRadio() const;
    unsigned int getSemilla() const;
};