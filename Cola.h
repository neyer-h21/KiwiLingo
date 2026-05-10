#pragma once
#include "Nodo.h"

template <typename T>
class Cola {
private:
	Nodo<T>* frente;
	Nodo<T>* final;
	// Función auxiliar recursiva para destruir nodos desde el último hacia el primero
	void vaciarAux(Nodo<T>* nodoActual) {
		// Caso Recursivo: Si hay un nodo después de mí, le digo que se destruya primero
		if (nodoActual->siguiente != nullptr) {
			vaciarAux(nodoActual->siguiente);
		}
		// Caso Base/Retorno: Una vez que los de atrás se destruyeron, me destruyo yo
		delete nodoActual;
	}
public:
	Cola() {
		frente = nullptr;
		final = nullptr;
	}
	~Cola() {
		vaciarRecursivo();
	}
	void Agregar_a_cola(T valor) {
		Nodo<T>* nuevo = new Nodo<T>(valor);
		if (final == nullptr) {
			frente = final = nuevo;
			return;
		}
		final->siguiente = nuevo;
		final = nuevo;
	}
	void Eliminar_frente() {
		if (frente == nullptr) return;
		Nodo<T>* temp = frente;
		frente = frente->siguiente;
		if (frente == nullptr)
			final = nullptr;
		delete temp;
	}
	T Obtener_front() {
		return frente ? frente->dato : T();
	}
	bool isEmpty() {
		return frente == nullptr;
	}

	// MÉTODO RECURSIVO 3: Vaciar toda la cola (Limpieza profunda)
	void vaciarRecursivo() {
		if (frente != nullptr) {
			vaciarAux(frente);
			frente = nullptr;
			final = nullptr;
		}
	}

};