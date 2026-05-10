#include "pch.h"
#include "Tienda.h"

void Tienda::intentarComprarEnergia(Persona* p, int ancho, int alto, float propX, float propY) {
	if (p->getMonedaKiwi() >= 10) {
		p->setEnergiaInfinita();
		InterfazConsola::escribirEnPantalla("¡Compra exitosa! Energia Infinita activada.", ancho, alto, propX, propY, 12, InterfazConsola::colorVerde + InterfazConsola::tNegrita);
	}
	else {
		InterfazConsola::escribirEnPantalla("No tienes suficientes KIWIS (Cuesta 10).", ancho, alto, propX, propY, 12, InterfazConsola::colorRojo);
	}
	Sleep(1500);
}