#include "Poligono.h"

#include <cmath>

namespace
{
    Vector2 restar(Vector2 a, Vector2 b)
    {
        return Vector2{a.x - b.x, a.y - b.y};
    }
    
    float punto(Vector2 a, Vector2 b)
    {
        return a.x * b.x + a.y * b.y;
    }
    
    float cruz(Vector2 a, Vector2 b)
    {
        return a.x * b.y - a.y * b.x;
    }

    void proyectar(const std::vector<Vector2>& pts, Vector2 eje, float& minimo, float& maximo)
    {
        minimo = std::numeric_limits<float>::max();
        maximo = std::numeric_limits<float>::lowest();
        for (const Vector2& p : pts)
        {
            float d = punto(p, eje);
            if (d < minimo) {minimo = d;}
            if (d > maximo) {maximo = d;}
        }
    }
}

Poligono::Poligono(std::vector<Vector2> vertices, Color color)
{
    this->vertices = vertices;
    this->color = color;
    recalcular();
}

void Poligono::recalcular()
{
    this->piezas.clear();
    const size_t n = this->vertices.size();

    if (n < 3)
    {
        this->centro = Vector2{0, 0};
        this->caja = Rectangle{0, 0, 0, 0};
        return;
    }

    float minX = std::numeric_limits<float>::max(), minY = minX;
    float maxX = std::numeric_limits<float>::lowest(), maxY = maxX;
    Vector2 suma{0, 0};

    for (const Vector2& vertice : this->vertices)
    {
        suma.x = suma.x + vertice.x;
        suma.y += vertice.y;
        
        if (vertice.x < minX) minX = vertice.x;
        if (vertice.x > maxX) maxX = vertice.x;
        if (vertice.y < minY) minY = vertice.y;
        if (vertice.y > maxY) maxY = vertice.y;
    }
    this->centro = Vector2{suma.x / n, suma.y / n};
    this->caja = Rectangle{minX, minY, maxX - minX, maxY - minY};

    if (esConvexo())
    {
        Pieza p;
        p.puntos = this->vertices;
        p.borde.assign(n, 1);
        p.centro = this->centro;
        this->piezas.push_back(std::move(p));
        return;
    }

    for (size_t i = 0; i < n; i++)
    {
        Vector2 a = this->vertices[i];
        Vector2 b = this->vertices[(i + 1) % n];
        if (std::fabs(cruz(restar(a, this->centro), 
            restar(b, this->centro))) < 1e-6f) continue;

        Pieza t;
        t.puntos = {this->centro, a, b};
        t.borde = {0, 1, 0};   // solo a -> b es borde real; las otras dos son internas
        t.centro = Vector2{(this->centro.x + a.x + b.x) / 3, (this->centro.y + a.y + b.y) / 3};
        this->piezas.push_back(std::move(t));
    }
}

Poligono Poligono::rectangulo(Vector2 centro, float ancho, float alto, 
                                float angulo, Color color)
{
    float c = std::cos(angulo);
    float s = std::sin(angulo);
    float hx = ancho / 2;
    float hy = alto / 2;
    Vector2 local[4] = {{-hx, -hy},{hx, -hy}, 
                        {hx, hy}, {-hx, hy}};

    std::vector<Vector2> v;
    for (const Vector2& l : local)
    {
        v.push_back(Vector2{centro.x + l.x * c - l.y * s,
                            centro.y + l.x * s + l.y * c});
    }
    return Poligono(std::move(v), color);
}

void Poligono::mover(Vector2 delta)
{
    for (Vector2& vertice : this->vertices)
    {
        vertice.x = vertice.x + delta.x; 
        vertice.y = vertice.y + delta.y;
    }
    
    for (Pieza& pieza : this->piezas)
    {
        for (Vector2& v : pieza.puntos)
        {
            v.x += delta.x; v.y += delta.y;
        }
        pieza.centro.x += delta.x; pieza.centro.y += delta.y;
    }
    
    this->centro.x = this->centro.x + delta.x;
    this->centro.y = this->centro.y + delta.y;
    this->caja.x   =  this->caja.x  + delta.x;
    this->caja.y   =  this->caja.y  + delta.y;
}

bool Poligono::checkColission(const Figura& figura, Contacto& contacto) const
{
    // Por ahora solo existe Poligono. Cuando haya Circulo, acá va el despacho por tipo.
    const Poligono* o = dynamic_cast<const Poligono*>(&figura);
    if (o == nullptr || this->piezas.empty() || o->piezas.empty()) return false;

    if (!CheckCollisionRecs(this->caja, o->caja)) return false;

    bool hay = false;
    float mayor = 0;

    for (const Pieza& pa : this->piezas)
    {
        for (const Pieza& pb : o->piezas)
        {
            Contacto c;
            if (contactoEntrePiezas(pa, pb, c) && c.profundidad > mayor)
            {
                mayor = c.profundidad;
                contacto = c;
                hay = true;
            }
        }
    }
    return hay;
}

bool Poligono::contactoEntrePiezas(const Pieza& a, const Pieza& b, Contacto& salida)
{
    float mejor = std::numeric_limits<float>::max();
    Vector2 mejorNormal{0, 0};

    // Ejes de 'a': la normal sale de 'a', 'b' debe salir por esa cara
    const size_t na = a.puntos.size();
    for (size_t k = 0; k < na; k++)
    {
        Vector2 p0 = a.puntos[k]; 
        Vector2 p1 = a.puntos[(k + 1) % na];
        Vector2 e = restar(p1, p0);
        float largo = std::sqrt(punto(e, e));
        if (largo < 1e-6f) continue;

        Vector2 n{e.y / largo, -e.x / largo};
        Vector2 medio{(p0.x + p1.x) / 2, (p0.y + p1.y) / 2};
        if (punto(n, restar(medio, a.centro)) < 0) n = Vector2{-n.x, -n.y};

        float minA, maxA, minB, maxB;
        proyectar(a.puntos, n, minA, maxA);
        proyectar(b.puntos, n, minB, maxB);

        float salidaPorCara = maxA - minB;   // empujar b a lo largo de +n
        float porAtras = maxB - minA;
        if (salidaPorCara <= 0 || porAtras <= 0) return false;

        if (a.borde[k] && salidaPorCara < mejor)
        {
            mejor = salidaPorCara;
            mejorNormal = n;
        }
    }

    // Ejes de 'b': la normal sale de 'b', 'b' retrocede en sentido contrario
    const size_t nb = b.puntos.size();
    for (size_t k = 0; k < nb; k++)
    {
        Vector2 p0 = b.puntos[k], p1 = b.puntos[(k + 1) % nb];
        Vector2 e = restar(p1, p0);
        float largo = std::sqrt(punto(e, e));
        if (largo < 1e-6f) continue;

        Vector2 m{e.y / largo, -e.x / largo};
        Vector2 medio{(p0.x + p1.x) / 2, (p0.y + p1.y) / 2};
        if (punto(m, restar(medio, b.centro)) < 0) m = Vector2{-m.x, -m.y};

        float minA, maxA, minB, maxB;
        proyectar(a.puntos, m, minA, maxA);
        proyectar(b.puntos, m, minB, maxB);

        float salidaPorCara = maxB - minA;   // empujar b a lo largo de -m
        float porAtras = maxA - minB;
        if (salidaPorCara <= 0 || porAtras <= 0) return false;

        if (b.borde[k] && salidaPorCara < mejor)
        {
            mejor = salidaPorCara;
            mejorNormal = Vector2{-m.x, -m.y};
        }
    }

    if (mejor == std::numeric_limits<float>::max()) return false;

    salida.normal = mejorNormal;
    salida.profundidad = mejor;
    return true;
}

bool Poligono::esConvexo() const
{
    const size_t n = this->vertices.size();
    int signo = 0;

    for (size_t i = 0; i < n; i++)
    {
        Vector2 a = this->vertices[i];
        Vector2 b = this->vertices[(i + 1) % n];
        Vector2 c = this->vertices[(i + 2) % n];

        float z = cruz(restar(b, a), restar(c, b));
        if (std::fabs(z) < 1e-6f) continue;

        int s = (z > 0) ? 1 : -1;
        if (signo == 0) signo = s;
        else if (s != signo) return false;
    }
    return true;
}

const std::vector<Vector2>& Poligono::getVertices() const
{
    return this->vertices;
}

void Poligono::dibujar() const
{
    const size_t n = this->vertices.size();
    if (n < 3) return;

    // DrawTriangle exige vértices en sentido antihorario en pantalla
    for (size_t i = 0; i < n; i++)
    {
        Vector2 a = this->vertices[i];
        Vector2 b = this->vertices[(i + 1) % n];

        if (cruz(restar(a, this->centro), restar(b, this->centro)) > 0)
            DrawTriangle(this->centro, b, a, this->color);
        else
            DrawTriangle(this->centro, a, b, this->color);
    }
}
