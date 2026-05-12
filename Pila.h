#pragma once
#include "Nodo.h"
template <typename T>
class Pila {
private:
	Nodo<T>* cima;
	// Función auxiliar recursiva
	int contarAux(Nodo<T>* nodoActual) {
		// Caso Base: Llegamos al fondo de la pila
		if (nodoActual == nullptr) {
			return 0;
		}
		// Caso Recursivo: 1 (este nodo) + los nodos que faltan debajo
		return 1 + contarAux(nodoActual->siguiente);
	}
public:
	Pila() {
		cima = nullptr;
	}
	void Agregar_a_cima(T valor) {
		Nodo<T>* nuevo = new Nodo<T>(valor);
		nuevo->siguiente = cima;
		cima = nuevo;
	}
	~Pila() {
		while (cima != nullptr) {
			Eliminar_cima();
		}
	}
	void Eliminar_cima() {
		if (cima == nullptr) return;
		Nodo<T>* temp = cima;
		cima = cima->siguiente;
		delete temp;
	}
	T get_Cima_dato() {
		return cima ? cima->dato : T();
	}
	bool isEmpty() {
		return cima == nullptr;
	}
	// MÉTODO RECURSIVO para contar elementos en la Pila
	int contarElementos() {
		return contarAux(cima);
	}
};