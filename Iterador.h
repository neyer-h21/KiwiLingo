#pragma once
#include "NodoDoble.h"
template <typename T>
class Iterador {
private:
	NodoDoble<T>* actual;
public:
	Iterador(NodoDoble<T>* nodo) : actual(nodo) {}

	// Sobrecarga del operador ++ (Avanzar)
	Iterador<T>& operator++() {
		if (actual) actual = actual->sig;
		return *this;
	}

	// Sobrecarga del operador * (Obtener valor)
	T& operator*() { return actual->elemento; }

	// Sobrecarga del operador != (Comparar fin)
	bool operator!=(const Iterador<T>& otro) const { return actual != otro.actual; }
};

