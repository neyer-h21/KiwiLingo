#pragma once
#include "Persona.h"
#include "InterfazConsola.h"
#include <windows.h>
class Tienda {
public:
	static void intentarComprarEnergia(Persona* p, int ancho, int alto, float propX, float propY);
};
