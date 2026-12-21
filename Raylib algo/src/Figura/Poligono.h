#pragma once
#include <future>
#include <raylib.h>
#include <vector>
#include "Figura.h"

class Poligono : public Figura
{
private:
    struct Pieza
    {
        std::vector<Vector2> puntos;
        std::vector<char> borde;
        Vector2 centro;
    };
    
    std::vector<Vector2> vertices;
    std::vector<Pieza> piezas;
    Color color;
    Vector2 centro;
    Rectangle caja;
    
    void recalcular();
    bool esConvexo() const;
    static bool contactoEntrePiezas(const Pieza& a, const Pieza& b, Contacto& salida);
    
public:
    Poligono(std::vector<Vector2> vertices, Color color);
    
    static Poligono rectangulo(Vector2 centro, float ancho, float alto, float angulo, Color color);
    
    void mover(Vector2 delta);
    const std::vector<Vector2>& getVertices() const;
    
    bool checkColission(const Figura& figura, Contacto& contacto) const override;
    void dibujar() const override; 
};
