#include "Planeta.h"

Planeta::Planeta(const Texture2D* sprite, Vector2 posicion, float radio, unsigned int semilla)
    : sprite(sprite), posicion(posicion), radio(radio), semilla(semilla)
{
}

bool Planeta::puedeAterrizar(Vector2 posNave) const
{
    return CheckCollisionPointCircle(posNave, this->posicion, this->radio);
}

void Planeta::dibujar(Vector2 posNave) const
{
    float dx = posNave.x - this->posicion.x;
    float dy = posNave.y - this->posicion.y;
    float limite = DISTANCIA_VISIBLE + this->radio;
    if (dx * dx + dy * dy > limite * limite) return;

    if (this->sprite == nullptr)
    {
        // Sin sprite: un color propio de cada planeta, sacado de su semilla
        const Color color{(unsigned char)(70 + (this->semilla & 0x7F)),
                          (unsigned char)(70 + ((this->semilla >> 8) & 0x7F)),
                          (unsigned char)(70 + ((this->semilla >> 16) & 0x7F)), 255};
        DrawCircleV(this->posicion, this->radio, color);
        return;
    }

    Rectangle origen{0, 0, (float)this->sprite->width, (float)this->sprite->height};
    Rectangle destino{this->posicion.x, this->posicion.y, this->radio * 2, this->radio * 2};
    Vector2 centro{this->radio, this->radio};   // el sprite queda centrado en 'posicion'
    DrawTexturePro(*this->sprite, origen, destino, centro, 0.0f, WHITE);
}

Vector2 Planeta::getPosicion() const { return this->posicion; }

float Planeta::getRadio() const { return this->radio; }

unsigned int Planeta::getSemilla() const { return this->semilla; }