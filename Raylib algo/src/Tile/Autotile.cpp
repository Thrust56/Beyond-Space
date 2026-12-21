#include "Autotile.h"
#include "../Mundo/Superficie.h"

bool esMismoTipo(const Superficie& sup, Celda vecino, TipoTile tipo)
{
    if (!sup.enLimites(vecino)) return true;
    return sup.tipoEn(vecino) == tipo;
}

unsigned char mascara4(bool n, bool e, bool s, bool o)
{
    unsigned char m = 0;
    if (n) m |= N;
    if (e) m |= E;
    if (s) m |= S;
    if (o) m |= O;
    return m;
}

Rectangle cuadroAutotile(const DefTile& d, unsigned char mascara)
{
    mascara &= 0x0F;
    const int columna = mascara % 4;
    const int fila = mascara / 4;
    
    return Rectangle {
        d.origen.x + columna * static_cast<float>(TAM_TILE),
        d.origen.y + fila * static_cast<float>(TAM_TILE),
        static_cast<float>(TAM_TILE),
        static_cast<float>(TAM_TILE)};
}
