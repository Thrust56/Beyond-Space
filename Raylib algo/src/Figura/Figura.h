#pragma once
#include <raylib.h>

struct Contacto
{
    Vector2 normal;
    float profundidad;
};

class Figura
{
public:
    virtual ~Figura() = default;
    virtual void dibujar() const = 0;
    virtual bool checkColission(const Figura& figura, Contacto& contacto) const = 0;
    
};
