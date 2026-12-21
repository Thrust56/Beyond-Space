#pragma once
#include "DefTile.h"

class Superficie;

enum Vecino : unsigned char { N = 1, E = 2, S = 4, O = 8 };      // 4 bits = 16 variantes

bool esMismoTipo(const Superficie& sup, Celda vecino, TipoTile tipo);
unsigned char mascara4(bool n, bool e, bool s, bool o);
Rectangle cuadroAutotile(const DefTile& d, unsigned char mascara);   // origen + (mascara%4, mascara/4) * TAM