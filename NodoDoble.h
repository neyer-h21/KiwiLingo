#pragma once
template <typename T>
class NodoDoble {
public: 
	T elemento;
	NodoDoble<T>* sig; // Puntero al siguiente
	NodoDoble<T>* ant; // Puntero al anterior

	
	NodoDoble(T e, NodoDoble<T>* s = nullptr, NodoDoble<T>* a = nullptr) : elemento(e), sig(s), ant(a) {}
};

