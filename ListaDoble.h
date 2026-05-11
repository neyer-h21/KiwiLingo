#pragma once
#include "NodoDoble.h"
#include "Iterador.h"

#include <functional> 
using namespace std;
typedef unsigned int uint; // Para mantener la nomenclatura que prefieres
template <typename T>
class ListaDoble {
private:
	Iterador<T>* iterador; // Para permitir iteración externa
	NodoDoble<T>* ini; // Apunta al primer elemento
	NodoDoble<T>* fin; // Apunta al último elemento
	uint lon;  // Cantidad de elementos

	// Función auxiliar privada que hace el trabajo recursivo
	T* buscarRecursivoAux(NodoDoble<T>* nodoActual, function<bool(T)> criterio) {
		if (nodoActual == nullptr) return nullptr;
		if (criterio(nodoActual->elemento)) return &(nodoActual->elemento);
		return buscarRecursivoAux(nodoActual->sig, criterio);
	}

	NodoDoble<T>* obtenerMitad(NodoDoble<T>* cabeza) {
		if (cabeza == nullptr || cabeza->sig == nullptr) return cabeza;

		NodoDoble<T>* lento = cabeza;
		NodoDoble<T>* rapido = cabeza->sig;

		while (rapido != nullptr && rapido->sig != nullptr) {
			lento = lento->sig;
			rapido = rapido->sig->sig;
		}
		return lento;
	}

	NodoDoble<T>* unirListas(NodoDoble<T>* izq, NodoDoble<T>* der, function<bool(T, T)> criterio) {
		if (izq == nullptr) return der;
		if (der == nullptr) return izq;

		NodoDoble<T>* resultado = nullptr;

		if (criterio(izq->elemento, der->elemento)) {
			resultado = izq;
			resultado->sig = unirListas(izq->sig, der, criterio);
		}
		else {
			resultado = der;
			resultado->sig = unirListas(izq, der->sig, criterio);
		}
		return resultado;
	}

	NodoDoble<T>* mergeSort(NodoDoble<T>* cabeza, function<bool(T, T)> criterio) {
		if (cabeza == nullptr || cabeza->sig == nullptr) return cabeza;

		NodoDoble<T>* mitad = obtenerMitad(cabeza);
		NodoDoble<T>* siguienteDeMitad = mitad->sig;

		mitad->sig = nullptr;

		NodoDoble<T>* izqOrdenada = mergeSort(cabeza, criterio);
		NodoDoble<T>* derOrdenada = mergeSort(siguienteDeMitad, criterio);

		return unirListas(izqOrdenada, derOrdenada, criterio);
	}

	void reconstruirPunteros() {
		if (ini == nullptr) return;

		NodoDoble<T>* actual = ini;
		actual->ant = nullptr;

		while (actual->sig != nullptr) {
			actual->sig->ant = actual;
			actual = actual->sig;
		}
		fin = actual;
	}

	// Funciones auxiliares para QuickSort
	void quickSortAux(NodoDoble<T>* low, NodoDoble<T>* high, function<bool(T, T)> criterio) {
		if (high != nullptr && low != high && low != high->sig) {
			NodoDoble<T>* p = particion(low, high, criterio);
			quickSortAux(low, p->ant, criterio);
			quickSortAux(p->sig, high, criterio);
		}
	}

	NodoDoble<T>* particion(NodoDoble<T>* low, NodoDoble<T>* high, function<bool(T, T)> criterio) {
		T pivot = high->elemento;
		NodoDoble<T>* i = low->ant;

		for (NodoDoble<T>* j = low; j != high; j = j->sig) {
			if (criterio(j->elemento, pivot)) {
				i = (i == nullptr) ? low : i->sig;
				T temp = i->elemento;
				i->elemento = j->elemento;
				j->elemento = temp;
			}
		}
		i = (i == nullptr) ? low : i->sig;
		if (i == nullptr) return nullptr;
		T temp = i->elemento;
		i->elemento = high->elemento;
		high->elemento = temp;
		return i;
	}

public:
	// CONSTRUCTOR Y DESTRUCTOR
	ListaDoble() : ini(nullptr), fin(nullptr), lon(0) {}

	~ListaDoble() {
		NodoDoble<T>* aux = ini;
		while (aux != nullptr) {
			NodoDoble<T>* temp = aux;
			aux = aux->sig;
			delete temp;
		}
	}

	uint longitud() { return lon; }
	bool esVacia() { return lon == 0; }

	void agregaFinal(T elem) {
		NodoDoble<T>* nuevo = new NodoDoble<T>(elem);
		if (esVacia()) {
			ini = fin = nuevo;
		}
		else {
			fin->sig = nuevo;
			nuevo->ant = fin;
			fin = nuevo;
		}
		lon++;
	}

	T* obtenerPos(uint pos) {
		if (pos >= lon) return nullptr;

		NodoDoble<T>* aux;
		if (pos > lon / 2) {
			aux = fin;
			for (uint i = lon - 1; i > pos; i--) aux = aux->ant;
		}
		else {
			aux = ini;
			for (uint i = 0; i < pos; i++) aux = aux->sig;
		}

		return &(aux->elemento);
	}

	void eliminarPos(uint pos) {
		if (pos >= lon) return;

		NodoDoble<T>* aux = ini;

		if (lon == 1) {
			ini = fin = nullptr;
		}
		else if (pos == 0) {
			ini = ini->sig;
			ini->ant = nullptr;
		}
		else if (pos == lon - 1) {
			aux = fin;
			fin = fin->ant;
			fin->sig = nullptr;
		}
		else {
			for (uint i = 0; i < pos; i++) aux = aux->sig;
			aux->ant->sig = aux->sig;
			aux->sig->ant = aux->ant;
		}

		delete aux;
		lon--;
	}

	T* buscar(function<bool(T)> criterio) {
		return buscarRecursivoAux(ini, criterio);
	}

	// ITERADOR
	Iterador<T> begin() { return Iterador<T>(ini); }
	Iterador<T> end() { return Iterador<T>(nullptr); }

	int obtenerPuesto(T elementoABuscar) {
		int puesto = 1;
		NodoDoble<T>* aux = ini;
		while (aux != nullptr) {
			if (aux->elemento == elementoABuscar) return puesto;
			aux = aux->sig;
			puesto++;
		}
		return -1;
	}

	// ALGORITMOS DE ORDENAMIENTO
	void ordenar(function<bool(T, T)> criterio) {
		if (lon < 2) return;
		ini = mergeSort(ini, criterio);
		reconstruirPunteros();
	}

	void ordenarQuick(function<bool(T, T)> criterio) {
		if (lon < 2) return;
		quickSortAux(ini, fin, criterio);
	}

	void ordenarShell(function<bool(T, T)> criterio) {
		if (lon < 2) return;

		vector<NodoDoble<T>*> nodos;
		NodoDoble<T>* actual = ini;
		while (actual != nullptr) {
			nodos.push_back(actual);
			actual = actual->sig;
		}

		int n = static_cast<int>(nodos.size());
		for (int gap = n / 2; gap > 0; gap /= 2) {
			for (int i = gap; i < n; i += 1) {
				T temp = nodos[i]->elemento;
				int j;
				for (j = i; j >= gap && criterio(temp, nodos[j - gap]->elemento); j -= gap) {
					nodos[j]->elemento = nodos[j - gap]->elemento;
				}
				nodos[j]->elemento = temp;
			}
		}
	}
};
