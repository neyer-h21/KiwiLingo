#pragma once
template <typename T>
class NodoDoble {
public: // <-- DEBE SER PUBLIC PARA QUE LA LISTA PUEDA CONECTARLOS
	T elemento;
	NodoDoble<T>* sig; // Puntero al siguiente
	NodoDoble<T>* ant; // Puntero al anterior

	// Constructor del nodo
	NodoDoble(T e, NodoDoble<T>* s = nullptr, NodoDoble<T>* a = nullptr) : elemento(e), sig(s), ant(a) {}
};

