#include "pch.h"
#include <iostream>
#include <conio.h>
#include <vector>
#include <string>
#include <cstdlib>
#include <windows.h>
#include <fstream>
#include <sstream>
#include <cctype>
#include <functional> 
#include <random>


// Le decimos explícitamente a Visual Studio que enlace la librería de interfaz de usuario
#pragma comment(lib, "user32.lib")

using namespace System;
using namespace std;

const int ARRIBA = 72;
const int ABAJO = 80;
const int ENTER = 13;
const int ESC = 27;
const int IZQUIERDA = 75;
const int DERECHA = 77;

typedef unsigned int uint; // Para mantener la nomenclatura que prefieres

// ==========================================================
// 1. NUEVA CLASE: INTERFAZ CONSOLA (Gestión Visual)
// ==========================================================
class InterfazConsola {
public:
	
	static string colorVerde;
	static string colorRosa ;
	static string colorAzul ;
	static string colorAmarillo ;
	static string colorRojo ;
	static string colorPlomo ;
	static string colorVerdeAgua ;
	static string colorReset ;
	static string textoNegrita ;
	static string textoSubrayado ;
	static string textoParpadeo ;

	static string colorMorado;
	static string colorCian;
	static string colorNaranja;
	

	// Estilos
	static const string tNegrita;
	static const string tSubrayado;
	static const string tParpadeo;

	static void gotoxy(short x, short y) {
		COORD pos = { x, y };
		SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), pos);
	}

	static int getConsoleWidth() {
		CONSOLE_SCREEN_BUFFER_INFO csbi;
		GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi);
		return csbi.srWindow.Right - csbi.srWindow.Left + 1;
	}

	static int getConsoleHeight() {
		CONSOLE_SCREEN_BUFFER_INFO csbi;
		GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi);
		return csbi.srWindow.Bottom - csbi.srWindow.Top + 1;
	}

	static void escribirCentrado(string texto, int anchoPantalla, int altoPantalla, float proporcionY, int ajusteY = 0, string color = "") {

		int posX = (anchoPantalla / 2) - (texto.length() / 2);
		int posY = altoPantalla * proporcionY + ajusteY;

		gotoxy(posX, posY);
		cout << color << texto << colorReset;
	}

	static void escribirEnPantalla(string texto, int anchoPantalla, int altoPantalla, float proporcionX, float proporcionY, int ajusteY = 0, string color = "") {
		int posX = anchoPantalla * proporcionX;
		int posY = altoPantalla * proporcionY + ajusteY;

		gotoxy(posX, posY);
		cout << color << texto << colorReset;
	}

	// Función para configurar la consola antes de dibujar
	static void ConfigurarConsola() {

		HWND consoleWindow = GetConsoleWindow();

		ShowWindow(consoleWindow, SW_MAXIMIZE);
		HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

		// ---> MAGIA AQUÍ: Forzamos la consola a leer caracteres especiales UTF-8 <---
		SetConsoleOutputCP(CP_UTF8);

		CONSOLE_FONT_INFOEX cfi = { 0 };
		cfi.cbSize = sizeof(cfi);
		cfi.nFont = 0;
		cfi.dwFontSize.X = 0;                  
		cfi.dwFontSize.Y = 16;                 
		cfi.FontFamily = FF_DONTCARE;
		cfi.FontWeight = FW_NORMAL;
		wcscpy_s(cfi.FaceName, L"Consolas");   
		SetCurrentConsoleFontEx(hConsole, FALSE, &cfi);
		Sleep(100);
		CONSOLE_SCREEN_BUFFER_INFO csbi;
		GetConsoleScreenBufferInfo(hConsole, &csbi);
		COORD newSize = { 0, 0 };
		newSize.X = csbi.srWindow.Right - csbi.srWindow.Left + 1;
		newSize.Y = csbi.srWindow.Bottom - csbi.srWindow.Top + 1;
		SetConsoleScreenBufferSize(hConsole, newSize);
		HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
		DWORD dwMode = 0;
		GetConsoleMode(hOut, &dwMode);
		dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING; 
		SetConsoleMode(hOut, dwMode);
	}
	static void dibujarArteASCII(const vector<string>& arte, string color, int offsetX, int offsetY, int ancho, int alto) {
		for (size_t i = 0; i < arte.size(); i++)
		{
			// Calculamos la posición dinámica
			int posX = (ancho - arte[i].length()) / 2 + offsetX;
			int posY = (alto / 2) - (arte.size() / 2) + i + offsetY;

			gotoxy(posX, posY);
			
			cout << color << arte[i] << colorReset;
		}
	};

};

// Inicialización de variables estáticas de InterfazConsola
string InterfazConsola::colorVerde = "\x1b[38;2;88;204;2m";
string InterfazConsola::colorRosa = "\x1b[38;2;255;105;180m";
string InterfazConsola::colorAzul = "\x1b[38;2;70;130;180m";
string InterfazConsola::colorAmarillo = "\x1b[38;2;215;219;75m";
string InterfazConsola::colorRojo = "\x1b[38;2;255;0;0m";
string InterfazConsola::colorPlomo = "\x1b[38;2;77;77;77m";
string InterfazConsola::colorVerdeAgua = "\x1b[38;2;63;217;181m";
string InterfazConsola::colorReset = "\x1b[0m";
string InterfazConsola::textoNegrita = "\x1b[1m";
string InterfazConsola::textoSubrayado = "\x1b[4m";
string InterfazConsola::textoParpadeo = "\x1b[5m";


string InterfazConsola::colorMorado = "\x1b[38;2;180;80;255m";
string InterfazConsola::colorCian = "\x1b[38;2;0;255;255m";
string InterfazConsola::colorNaranja = "\x1b[38;2;255;150;40m";


// ---> ¡AGREGA ESTAS 3 LÍNEAS PARA SOLUCIONAR EL ERROR! <---
const string InterfazConsola::tNegrita = "\x1b[1m";
const string InterfazConsola::tSubrayado = "\x1b[4m";
const string InterfazConsola::tParpadeo = "\x1b[5m";

template <typename T>
class NodoDoble {
public: // <-- DEBE SER PUBLIC PARA QUE LA LISTA PUEDA CONECTARLOS
	T elemento;
	NodoDoble<T>* sig; // Puntero al siguiente
	NodoDoble<T>* ant; // Puntero al anterior

	// Constructor del nodo
	NodoDoble(T e, NodoDoble<T>* s = nullptr, NodoDoble<T>* a = nullptr) : elemento(e), sig(s), ant(a) {}
};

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





class Progreso {
private:
	vector < vector<bool >> matriz;
public:
	Progreso() {
		matriz = {
			// esta llevando el curso[0][0] / completo el curso[0][1] / Unidad_1_activo[0][2]/ Unidad_2_activo[0][3] / Leccion_1_activo [0][4]/ Leccion_2_activo[0][5]
			/*Ingles*/	{false, false, false, false, false, false},
			// esta llevando el curso[1][0] / completo el curso[1][1] / Unidad_1_activo[1][2]/ Unidad_2_activo[1][3] / Leccion_1_activo [1][4]/ Leccion_2_activo[1][5]
			/*Aleman*/	{false, false, false, false, false, false} 
		};

	}
	bool getValor(int idioma, int index) { return matriz[idioma][index]; }
	void setValor(int idioma, int index, bool val) { matriz[idioma][index] = val; }
	vector<vector<bool>>& getMatriz() { return matriz; }
};


class Persona {
private:
	string nombre_usuario;
	string contrasena;
	int experiencia;
	int experienciaIngles;
	int experienciaAleman;
	int monedaKiwi;
	int energia;
	Progreso miProgreso;
	
public:
	Persona() {
		nombre_usuario = "";
		contrasena = "";
		experiencia = 0;
		monedaKiwi = 0;
		energia = 0;
		// El progreso ya se inicializa falso por defecto arriba
	}
	Persona(string nombre_usuario, string contrasena) {
		this->nombre_usuario = nombre_usuario;
		this->contrasena = contrasena;
		this->experiencia = 0;
		this->experienciaIngles = 0;
		this->experienciaAleman = 0;
		this->monedaKiwi = 5; // PRUEBA REALIDAD 5
		this->energia = 25;
	}
	string getNombreUsuario() { return nombre_usuario; }
	string getIdiomas() { 
		if (miProgreso.getValor(0, 0) && miProgreso.getValor(1, 0)) return "Ingles / Aleman";
		if (miProgreso.getValor(0, 0)) return "Ingles";
		if (miProgreso.getValor(1, 0)) return "Aleman";
		return "Ninguno";
	}
	string getContrasena() { return contrasena; }
	int getExperiencia() { return experiencia; }
	int getExperienciaIngles() { return experienciaIngles; }
	int getExperienciaAleman() { return experienciaAleman; }
	int getMonedaKiwi() { return monedaKiwi; }
	int getEnergia() { return energia; }

	bool getMedallaU1INGLES() { return miProgreso.getValor(0, 3); }
	bool getMedallaU2INGLES() { return miProgreso.getValor(0, 1); }
	bool getMedallaU1ALEMAN() { return miProgreso.getValor(1, 3); }
	bool getMedallaU2ALEMAN() { return miProgreso.getValor(1, 1); }
	
	void setAgregarExperienciaIngles(int exp) { experienciaIngles += exp; experiencia += exp; }
	void setAgregarExperienciaAleman(int exp) { experienciaAleman += exp; experiencia += exp; }
	void setAgregarMonedaKiwi(int moneda) { monedaKiwi += moneda; }
	void setActivarIngles() { miProgreso.setValor(0, 0, true); }
	void setActivarAleman() { miProgreso.setValor(1, 0, true); }
	void setCompletarCursoIngles() { miProgreso.setValor(0, 1, true); }
	void setCompletarCursoAleman() { miProgreso.setValor(1, 1, true); }

	void setActivarUnidadInglesPorNumero(int u) { if (u == 1) miProgreso.setValor(0, 2, true); else miProgreso.setValor(0, 3, true); }
	void setActivarUnidadAlemanPorNumero(int u) { if (u == 1) miProgreso.setValor(1, 2, true); else miProgreso.setValor(1, 3, true); }

	void setActivarLeccionInglesPorNumero(int l) { if (l == 1) miProgreso.setValor(0, 4, true); else miProgreso.setValor(0, 5, true); }
	void setActivarLeccionAlemanPorNumero(int l) { if (l == 1) miProgreso.setValor(1, 4, true); else miProgreso.setValor(1, 5, true); }

	void setDesactivarLeccionInglesPorNumero(int l) { if (l == 2) miProgreso.setValor(0, 5, false); }
	void setDesactivarLeccionAlemanPorNumero(int l) { if (l == 2) miProgreso.setValor(1, 5, false); }
	void setEnergiaInfinita() { energia = 9999; monedaKiwi -= 10; }

	void gastarEnergia(int costo) {
		if (energia < 9000) { // Si no compró la energía infinita
			energia -= costo;
		}
	}

	bool getInglesActivo_o_no() { return miProgreso.getValor(0, 0); }
	bool getAlemanActivo_o_no() { return miProgreso.getValor(1, 0); }
	bool getSe_completoCursoIngles_o_no() { return miProgreso.getValor(0,1); }
	bool getSe_completoCursoAleman_o_no() { return miProgreso.getValor(1,1); }
	bool getUnidadInglesActivo_o_no(int u) { return u == 1 ? miProgreso.getValor(0, 2) : miProgreso.getValor(0, 3); }
	bool getUnidadAlemanActivo_o_no(int u) { return u == 1 ? miProgreso.getValor(1, 2) : miProgreso.getValor(1, 3); }
	bool getLeccionInglesActivo_o_no(int l) { return l == 1 ? miProgreso.getValor(0, 4) : miProgreso.getValor(0, 5); }
	bool getLeccionAlemanActivo_o_no(int l) { return l == 1 ? miProgreso.getValor(1, 4) : miProgreso.getValor(1, 5); }
	
	string serializar() {
		stringstream ss;
		ss << nombre_usuario << "|" << contrasena << "|" << experienciaIngles<< "|" << experienciaAleman << "|" << experiencia << "|" << monedaKiwi << "|" << energia << "|";
		auto& matriz = miProgreso.getMatriz();
		for (int i = 0; i < matriz.size(); i++) {
			for (int j = 0; j < matriz[i].size(); j++) {
				ss << (matriz[i][j] ? "1" : "0");
				if (!(i == matriz.size() - 1 && j == matriz[i].size() - 1)) ss << "|";
			}
		}
		return ss.str();
	}

	void deserializar(vector<string>& datosLinea) {
		// 7 atributos base + 12 celdas booleanas de progreso = 19
		if (datosLinea.size() >= 19) {
			nombre_usuario = datosLinea[0];
			contrasena = datosLinea[1];
			experienciaIngles = stoi(datosLinea[2]);
			experienciaAleman = stoi(datosLinea[3]);
			experiencia = stoi(datosLinea[4]);
			monedaKiwi = stoi(datosLinea[5]);
			energia = stoi(datosLinea[6]);

			int index = 7; // <--- CORRECCIÓN VITAL: Ahora la matriz empieza en la posición 7
			auto& matriz = miProgreso.getMatriz();
			for (int i = 0; i < matriz.size(); i++) {
				for (int j = 0; j < matriz[i].size(); j++) {
					miProgreso.setValor(i, j, datosLinea[index] == "1");
					index++;
				}
			}
		}
	}
};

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

	/*NodoDoble<T>* mergeSort(NodoDoble<T>* cabeza, function<bool(T, T)> criterio) {
		if (cabeza == nullptr || cabeza->sig == nullptr) return cabeza;

		NodoDoble<T>* mitad = obtenerMitad(cabeza);
		NodoDoble<T>* siguienteDeMitad = mitad->sig;

		mitad->sig = nullptr;

		NodoDoble<T>* izqOrdenada = mergeSort(cabeza, criterio);
		NodoDoble<T>* derOrdenada = mergeSort(siguienteDeMitad, criterio);

		return unirListas(izqOrdenada, derOrdenada, criterio);
	}*/

	/*void reconstruirPunteros() {
		if (ini == nullptr) return;

		NodoDoble<T>* actual = ini;
		actual->ant = nullptr;

		while (actual->sig != nullptr) {
			actual->sig->ant = actual;
			actual = actual->sig;
		}
		fin = actual;
	}*/

	//// Funciones auxiliares para QuickSort
	//void quickSortAux(NodoDoble<T>* low, NodoDoble<T>* high, function<bool(T, T)> criterio) {
	//	if (high != nullptr && low != high && low != high->sig) {
	//		NodoDoble<T>* p = particion(low, high, criterio);
	//		quickSortAux(low, p->ant, criterio);
	//		quickSortAux(p->sig, high, criterio);
	//	}
	//}

	/*NodoDoble<T>* particion(NodoDoble<T>* low, NodoDoble<T>* high, function<bool(T, T)> criterio) {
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
		T temp = i->elemento;
		i->elemento = high->elemento;
		high->elemento = temp;
		return i;
	}*/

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
	//NodoDoble<T>* particion(NodoDoble<T>* l, NodoDoble<T>* h, function<bool(T, T)> criterio) {
	//	T x = h->elemento;
	//	NodoDoble<T>* i = l->ant;

	//	for (NodoDoble<T>* j = l; j != h; j = j->sig) {
	//		if (criterio(j->elemento, x)) {
	//			i = (i == nullptr) ? l : i->sig;
	//			if (i != nullptr) {
	//				std::swap(i->elemento, j->elemento); // Usamos std::swap explícitamente
	//			}

	//		}
	//	}
	//	i = (i == nullptr) ? l : i->sig;
	//	if (i != nullptr) { // Solo intercambia si 'i' no es NULL
	//		std::swap(i->elemento, h->elemento);
	//	}
	//	//std::swap(i->elemento, h->elemento); // Usamos std::swap explícitamente
	//	return i;
	//}

	//// 2. LUEGO PONEMOS EL QUICKSORT ITERATIVO
	//void ordenarQuick(function<bool(T, T)> criterio) {
	//	if (lon < 2 || ini == nullptr) return;

	//	// SOLUCIÓN C2131: Usamos memoria dinámica para el arreglo
	//	NodoDoble<T>** stack = new NodoDoble<T>*[lon];
	//	int top = -1;

	//	// Empujar valores iniciales
	//	stack[++top] = ini;
	//	stack[++top] = fin;

	//	while (top >= 0) {
	//		// Sacar los punteros fin y de inicio
	//		NodoDoble<T>* h = stack[top--];
	//		NodoDoble<T>* l = stack[top--];

	//		// Partición
	//		NodoDoble<T>* pivote = particion(l, h, criterio);

	//		// Si hay elementos a la izquierda del pivote, empujarlos a la pila
	//		if (pivote != nullptr && pivote != l && pivote->ant != nullptr) {
	//			stack[++top] = l;
	//			stack[++top] = pivote->ant;
	//		}

	//		// Si hay elementos a la derecha del pivote, empujarlos a la pila
	//		if (pivote != nullptr && pivote->sig != nullptr && pivote != h) {
	//			stack[++top] = pivote->sig;
	//			stack[++top] = h;
	//		}
	//	}

	//	// Liberamos la memoria dinámica de nuestro arreglo auxiliar
	//	delete[] stack;
	//}



	void quickSortVector(vector<Persona*>& arr, int low, int high, function<bool(Persona*, Persona*)> criterio) {
		if (low >= high) return;

		// Elegir el pivote en el medio garantiza O(log n) niveles de recursión
		int mid = low + (high - low) / 2;
		Persona* pivote = arr[mid];

		int i = low, j = high;
		while (i <= j) {
			while (criterio(arr[i], pivote)) i++;
			while (criterio(pivote, arr[j])) j--;

			if (i <= j) {
				swap(arr[i], arr[j]);
				i++;
				j--;
			}
		}

		quickSortVector(arr, low, j, criterio);
		quickSortVector(arr, i, high, criterio);
	}

	void merge(vector<Persona*>& arr, int l, int m, int r, function<bool(Persona*, Persona*)> criterio) {
		vector<Persona*> temp(r - l + 1);
		int i = l, j = m + 1, k = 0;

		while (i <= m && j <= r) {
			if (criterio(arr[i], arr[j])) temp[k++] = arr[i++];
			else temp[k++] = arr[j++];
		}
		while (i <= m) temp[k++] = arr[i++];
		while (j <= r) temp[k++] = arr[j++];
		for (int p = 0; p < k; p++) arr[l + p] = temp[p];
	}

	void mergeSortVector(vector<Persona*>& arr, int l, int r, function<bool(Persona*, Persona*)> criterio) {
		if (l < r) {
			int m = l + (r - l) / 2;
			mergeSortVector(arr, l, m, criterio);
			mergeSortVector(arr, m + 1, r, criterio);
			merge(arr, l, m, r, criterio);
		}
	}
	void shellSortVector(vector<Persona*>& arr, function<bool(Persona*, Persona*)> criterio) {
		int n = arr.size();
		for (int gap = n / 2; gap > 0; gap /= 2) {
			for (int i = gap; i < n; i++) {
				Persona* temp = arr[i];
				int j;
				for (j = i; j >= gap && criterio(temp, arr[j - gap]); j -= gap) {
					arr[j] = arr[j - gap];
				}
				arr[j] = temp;
			}
		}
	}
	
};

template <class T>
struct NodoHash {
	string clave;
	T dato;
	NodoHash<T>* siguiente;

	NodoHash(string c, T d) : clave(c), dato(d), siguiente(nullptr) {}
};

template <class T>
class HashTable {
private:
	NodoHash<T>** tabla; // Arreglo dinámico de punteros a nodos
	int capacidad;
	int cantidadElementos;

	// EL REQUISITO DE LA RÚBRICA: Función Matemática Compleja (Polynomial Rolling Hash)
	int funcionHashPropia(string clave) {
		long long hashValor = 0;
		long long p = 31;          // Número primo base
		long long m = 1e9 + 9;     // Número primo grande para el módulo
		long long p_pow = 1;

		for (char c : clave) {
			// Se calcula el valor numérico del carácter y se aplica la fórmula polinómica
			hashValor = (hashValor + c * p_pow) % m;
			p_pow = (p_pow * p) % m;
		}

		// Retornamos el índice dentro del tamaño del arreglo
		return hashValor % capacidad;
	}

public:
	// Por defecto le damos un tamaño primo cercano a tu masa de datos esperada
	HashTable() {
		capacidad = 3021;
		cantidadElementos = 0;
		tabla = new NodoHash<T>*[capacidad];
		for (int i = 0; i < capacidad; i++) {
			tabla[i] = nullptr;
		}
	}

	~HashTable() {
		// Método de mantenimiento y limpieza de memoria
		for (int i = 0; i < capacidad; i++) {
			NodoHash<T>* actual = tabla[i];
			while (actual != nullptr) {
				NodoHash<T>* aBorrar = actual;
				actual = actual->siguiente;
				delete aBorrar;
			}
		}
		delete[] tabla;
	}

	// 1. Método para insertar en O(1)
	void insertar(string clave, T dato) {
		int indice = funcionHashPropia(clave);
		NodoHash<T>* nuevoNodo = new NodoHash<T>(clave, dato);

		// Inserción al inicio de la lista enlazada del bucket (manejo de colisiones)
		if (tabla[indice] == nullptr) {
			tabla[indice] = nuevoNodo;
		}
		else {
			nuevoNodo->siguiente = tabla[indice];
			tabla[indice] = nuevoNodo;
		}
		cantidadElementos++;
	}

	// 2. Método para buscar en O(1)
	T buscar(string clave) {
		int indice = funcionHashPropia(clave);
		NodoHash<T>* actual = tabla[indice];

		while (actual != nullptr) {
			if (actual->clave == clave) {
				return actual->dato; // Retorna el puntero al objeto
			}
			actual = actual->siguiente;
		}
		return nullptr; // Si no existe, retorna nulo
	}
};

// =========================================================================
// ESTRUCTURA BASE: ÁRBOL BINARIO DE BÚSQUEDA (BST) - Para el Glosario A-Z
// =========================================================================

template <class T>
struct NodoBinario {
	string clave; // La palabra que usaremos para ordenar (Ej: "manzana")
	T dato;       // El puntero al objeto (Vocabulario)
	NodoBinario* izq;
	NodoBinario* der;

	NodoBinario(string c, T d) : clave(c), dato(d), izq(nullptr), der(nullptr) {}
};

template <class T>
class ArbolBinario {
private:
	NodoBinario<T>* raiz;

	// Función recursiva para insertar manteniendo el orden (menores a la izq, mayores a la der)
	NodoBinario<T>* insertarAux(NodoBinario<T>* nodo, string clave, T dato) {
		if (nodo == nullptr) {
			return new NodoBinario<T>(clave, dato);
		}
		// Comparación alfabética de strings nativa de C++
		if (clave < nodo->clave) {
			nodo->izq = insertarAux(nodo->izq, clave, dato);
		}
		else if (clave > nodo->clave) {
			nodo->der = insertarAux(nodo->der, clave, dato);
		}
		return nodo; // Si es igual, no lo insertamos (evitamos duplicados)
	}

	// Función recursiva In-Order (Izquierda -> Raíz -> Derecha)
	// Nos permite extraer los datos en perfecto orden ascendente (A-Z)
	template <typename Lambda>
	void inOrderAux(NodoBinario<T>* nodo, Lambda accion) {
		if (nodo != nullptr) {
			inOrderAux(nodo->izq, accion);
			accion(nodo->dato); // Ejecutamos la lambda (imprimir, guardar, etc.)
			inOrderAux(nodo->der, accion);
		}
	}

public:
	ArbolBinario() {
		raiz = nullptr;
	}

	void insertar(string clave, T dato) {
		raiz = insertarAux(raiz, clave, dato);
	}

	// Método público que recibe una función Lambda
	template <typename Lambda>
	void recorrerInOrder(Lambda accion) {
		inOrderAux(raiz, accion);
	}
};


template <class T>
struct NodoAVL {
	int clave; // En este caso será la Experiencia (XP)
	T dato;    // Puntero al objeto Persona
	NodoAVL* izq;
	NodoAVL* der;
	int altura;

	NodoAVL(int c, T d) : clave(c), dato(d), izq(nullptr), der(nullptr), altura(1) {}
};

template <class T>
class ArbolAVL {
private:
	NodoAVL<T>* raiz;

	int altura(NodoAVL<T>* N) {
		if (N == nullptr) return 0;
		return N->altura;
	}

	int obtenerBalance(NodoAVL<T>* N) {
		if (N == nullptr) return 0;
		return altura(N->izq) - altura(N->der);
	}

	// Rotaciones Matemáticas para mantener el tiempo O(log n)
	NodoAVL<T>* rotarDerecha(NodoAVL<T>* y) {
		NodoAVL<T>* x = y->izq;
		NodoAVL<T>* T2 = x->der;
		x->der = y;
		y->izq = T2;
		y->altura = max(altura(y->izq), altura(y->der)) + 1;
		x->altura = max(altura(x->izq), altura(x->der)) + 1;
		return x;
	}

	NodoAVL<T>* rotarIzquierda(NodoAVL<T>* x) {
		NodoAVL<T>* y = x->der;
		NodoAVL<T>* T2 = y->izq;
		y->izq = x;
		x->der = T2;
		x->altura = max(altura(x->izq), altura(x->der)) + 1;
		y->altura = max(altura(y->izq), altura(y->der)) + 1;
		return y;
	}

	NodoAVL<T>* insertarNodo(NodoAVL<T>* nodo, int clave, T dato) {
		// 1. Inserción normal de Árbol Binario (Acepta duplicados enviándolos a la derecha)
		if (nodo == nullptr)
			return new NodoAVL<T>(clave, dato);

		if (clave < nodo->clave)
			nodo->izq = insertarNodo(nodo->izq, clave, dato);
		else
			nodo->der = insertarNodo(nodo->der, clave, dato);

		// 2. Actualizar altura
		nodo->altura = 1 + max(altura(nodo->izq), altura(nodo->der));

		// 3. Obtener el factor de balance
		int balance = obtenerBalance(nodo);

		// 4. Casos de desbalanceo (Rotaciones)
		// Caso Izquierda Izquierda
		if (balance > 1 && clave < nodo->izq->clave)
			return rotarDerecha(nodo);

		// Caso Derecha Derecha
		if (balance < -1 && clave >= nodo->der->clave)
			return rotarIzquierda(nodo);

		// Caso Izquierda Derecha
		if (balance > 1 && clave >= nodo->izq->clave) {
			nodo->izq = rotarIzquierda(nodo->izq);
			return rotarDerecha(nodo);
		}

		// Caso Derecha Izquierda
		if (balance < -1 && clave < nodo->der->clave) {
			nodo->der = rotarDerecha(nodo->der);
			return rotarIzquierda(nodo);
		}

		return nodo;
	}

	// Recorrido In-Order Inverso: Derecha -> Raíz -> Izquierda (De Mayor a Menor XP)
	template <typename Lambda>
	void inOrderInverso(NodoAVL<T>* nodo, Lambda accion) {
		if (nodo != nullptr) {
			inOrderInverso(nodo->der, accion);
			accion(nodo->dato); // Ejecutamos la función lambda sobre el dato
			inOrderInverso(nodo->izq, accion);
		}
	}

public:
	ArbolAVL() : raiz(nullptr) {}

	void insertar(int clave, T dato) {
		raiz = insertarNodo(raiz, clave, dato);
	}

	template <typename Lambda>
	void procesarRanking(Lambda accion) {
		inOrderInverso(raiz, accion);
	}
};


//Grafo.h======================================================================000
// =========================================================================
// ESTRUCTURA AVANZADA: GRAFO (Para la Red Social "Comunidad Kiwi")
// =========================================================================

template <typename T>
struct AristaGrafo {
	T destino;
	int peso; // Podría representar el nivel de afinidad o días de amistad
	AristaGrafo(T d, int p = 1) : destino(d), peso(p) {}
};

template <typename T>
struct VerticeGrafo {
	T dato;
	vector<AristaGrafo<T>> adyacentes; // Lista de amigos
	VerticeGrafo(T d) : dato(d) {}
};

template <typename T>
class Grafo {
private:
	vector<VerticeGrafo<T>> vertices;

	// Función auxiliar para encontrar el índice de un vértice
	int buscarVertice(T dato) {
		for (int i = 0; i < vertices.size(); i++) {
			if (vertices[i].dato == dato) return i;
		}
		return -1;
	}

public:
	Grafo() {}

	void insertarVertice(T dato) {
		if (buscarVertice(dato) == -1) {
			vertices.push_back(VerticeGrafo<T>(dato));
		}
	}

	// Insertamos amistad (Es un grafo NO dirigido, la amistad es mutua)
	void insertarArista(T origen, T destino, int peso = 1) {
		int iOrigen = buscarVertice(origen);
		int iDestino = buscarVertice(destino);

		if (iOrigen != -1 && iDestino != -1) {
			// Verificamos que la amistad no exista ya
			bool existe = false;
			for (auto& arista : vertices[iOrigen].adyacentes) {
				if (arista.destino == destino) { existe = true; break; }
			}

			if (!existe) {
				vertices[iOrigen].adyacentes.push_back(AristaGrafo<T>(destino, peso));
				vertices[iDestino].adyacentes.push_back(AristaGrafo<T>(origen, peso));
			}
		}
	}

	// =========================================================
	// ALGORITMO BFS (Búsqueda en Anchura) - Sugerencia de Amigos
	// Complejidad: O(V + E)
	// =========================================================
	vector<T> sugerirAmigosBFS(T usuarioActual, function<bool(T, T)> sonIguales) {
		vector<T> sugerencias;
		int indexUsuario = buscarVertice(usuarioActual);
		if (indexUsuario == -1) return sugerencias;

		// 1. Obtener la lista de mis amigos directos
		vector<T> misAmigos;
		for (auto& arista : vertices[indexUsuario].adyacentes) {
			misAmigos.push_back(arista.destino);
		}

		// 2. Explorar los amigos de mis amigos usando un enfoque BFS simplificado
		for (T amigo : misAmigos) {
			int indexAmigo = buscarVertice(amigo);
			if (indexAmigo != -1) {
				for (auto& aristaAmigo : vertices[indexAmigo].adyacentes) {
					T amigoDeAmigo = aristaAmigo.destino;

					// Condiciones para sugerir: 
					// a) No soy yo mismo
					// b) No es alguien que ya es mi amigo
					// c) No lo he sugerido ya en la lista
					if (!sonIguales(amigoDeAmigo, usuarioActual)) {

						bool yaEsAmigo = false;
						for (T ma : misAmigos) {
							if (sonIguales(ma, amigoDeAmigo)) yaEsAmigo = true;
						}

						bool yaEstaSugerido = false;
						for (T sug : sugerencias) {
							if (sonIguales(sug, amigoDeAmigo)) yaEstaSugerido = true;
						}

						if (!yaEsAmigo && !yaEstaSugerido) {
							sugerencias.push_back(amigoDeAmigo);
						}
					}
				}
			}
		}
		return sugerencias; // Retornamos la lista de amigos sugeridos
	}

	// Método para obtener los amigos de un usuario
	vector<T> obtenerAmigos(T usuario) {
		vector<T> lista;
		int index = buscarVertice(usuario);
		if (index != -1) {
			for (auto& arista : vertices[index].adyacentes) {
				lista.push_back(arista.destino);
			}
		}
		return lista;
	}
	vector<vector<string>> obtenerConexiones(function<string(T)> getNombre) {
		vector<vector<string>> conexiones;
		for (auto& v : vertices) {
			for (auto& arista : v.adyacentes) {
				// Truco: Para no duplicar (A|B y B|A), solo guardamos A|B ordenado alfabéticamente
				if (getNombre(v.dato) < getNombre(arista.destino)) {
					conexiones.push_back({ getNombre(v.dato), getNombre(arista.destino) });
				}
			}
		}
		return conexiones;
	}
};
//Grafo.h======================================================================000


//Nodo.h======================================================================000
template <typename T>
class Nodo {
public:
	T dato;
	Nodo<T>* siguiente;

	Nodo(T valor) {
		dato = valor;
		siguiente = nullptr;
	}
};
//Nodo.h======================================================================000

//pila.h======================================================================000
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
	// MÉTODO RECURSIVO 2: Contar elementos en la Pila
	int contarElementos() {
		return contarAux(cima);
	}
};
//pila.h======================================================================000

//cola.h======================================================================000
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
//cola.h======================================================================000

//GestorArchivo.h======================================================================000
class GestorArchivoService {
public:
	// Constructor
	GestorArchivoService() {};

	// ===== GUARDAR archivo de TEXTO (una linea) =====
	void guardar(string nombreArchivo, vector<int> datos, char delimitador) {
		ofstream archivo(nombreArchivo);
		if (archivo.is_open()) {
			for (int i = 0; i < datos.size(); i++) {
				archivo << datos[i];
				if (i < datos.size() - 1) {
					archivo << delimitador;
				}
			}
			archivo.close();
		}
	};
	void guardar(string nombreArchivo, vector<string> datos, char delimitador) {
		ofstream archivo(nombreArchivo);
		if (archivo.is_open()) {
			for (int i = 0; i < datos.size(); i++) {
				archivo << datos[i];
				if (i < datos.size() - 1) {
					archivo << delimitador;
				}
			}
			archivo.close();
		}
	};

	// ===== GUARDAR archivo de TEXTO (multiples lineas) =====
	void guardarLineas(string nombreArchivo, vector<vector<int>> lineas, char delimitador) {
		ofstream archivo(nombreArchivo);
		if (archivo.is_open()) {
			for (int i = 0; i < lineas.size(); i++) {
				// Guardar cada linea (cada objeto)
				for (int j = 0; j < lineas[i].size(); j++) {
					archivo << lineas[i][j];
					if (j < lineas[i].size() - 1) {
						archivo << delimitador;
					}
				}
				// Salto de linea al final de cada objeto
				if (i < lineas.size() - 1) {
					archivo << endl;
				}
			}
			archivo.close();
		}
	};
	void guardarLineas(string nombreArchivo, vector<vector<string>> lineas, char delimitador) {
		ofstream archivo(nombreArchivo);
		if (archivo.is_open()) {
			for (int i = 0; i < lineas.size(); i++) {
				for (int j = 0; j < lineas[i].size(); j++) {
					archivo << lineas[i][j];
					if (j < lineas[i].size() - 1) {
						archivo << delimitador;
					}
				}
				if (i < lineas.size() - 1) {
					archivo << endl;
				}
			}
			archivo.close();
		}
	};

	// ===== LEER archivo de TEXTO (una linea) =====
	vector<int> leerInt(string nombreArchivo, char delimitador) {
		vector<int> datos;
		ifstream archivo(nombreArchivo);

		if (archivo.is_open()) {
			string linea;
			if (getline(archivo, linea)) {
				stringstream ss(linea);
				string valor;

				while (getline(ss, valor, delimitador)) {
					datos.push_back(stoi(valor));
				}
			}
			archivo.close();
		}

		return datos;
	}
	vector<string> leerString(string nombreArchivo, char delimitador) {
		vector<string> datos;
		ifstream archivo(nombreArchivo);

		if (archivo.is_open()) {
			string linea;
			if (getline(archivo, linea)) {
				stringstream ss(linea);
				string valor;

				while (getline(ss, valor, delimitador)) {
					datos.push_back(valor);
				}
			}
			archivo.close();
		}

		return datos;
	};

	// ===== LEER archivo de TEXTO (multiples lineas) =====
	vector<vector<int>> leerLineasInt(string nombreArchivo, char delimitador) {
		vector<vector<int>> lineas;
		ifstream archivo(nombreArchivo);

		if (archivo.is_open()) {
			string linea;
			while (getline(archivo, linea)) {
				vector<int> datosLinea;
				stringstream ss(linea);
				string valor;

				while (getline(ss, valor, delimitador)) {
					datosLinea.push_back(stoi(valor));
				}
				lineas.push_back(datosLinea);
			}
			archivo.close();
		}

		return lineas;
	}
	vector<vector<string>> leerLineasString(string nombreArchivo, char delimitador) {
		vector<vector<string>> lineas;
		ifstream archivo(nombreArchivo);

		if (archivo.is_open()) {
			string linea;
			while (getline(archivo, linea)) {
				vector<string> datosLinea;
				stringstream ss(linea);
				string valor;

				while (getline(ss, valor, delimitador)) {
					datosLinea.push_back(valor);
				}
				lineas.push_back(datosLinea);
			}
			archivo.close();
		}
		else {
			// MENSAJE DE ERROR CLAVE
			cout << "ERROR: No se pudo abrir el archivo '" << nombreArchivo << "'.\n";
			cout << "Verifica que el archivo exista y este en el directorio correcto.\n";
		}

		return lineas;
	};

	// ===== LEER todas las lineas de un archivo (sin delimitador) =====
	vector<string> leerTodasLineas(string nombreArchivo) {
		vector<string> lineas;
		ifstream archivo(nombreArchivo);

		if (archivo.is_open()) {
			string linea;
			while (getline(archivo, linea)) {
				lineas.push_back(linea);
			}
			archivo.close();
		}

		return lineas;
	};

	// ===== UTILIDADES =====
	bool archivoExiste(string nombreArchivo) {
		ifstream archivo(nombreArchivo);
		return archivo.good();
	};
};
//GestorArchivo.h======================================================================000

//Ejercicio..h======================================================================000
class Ejercicio {
private:
	string pregunta;
	vector<string> opciones;
	char respuesta;

public:
	Ejercicio() {
		pregunta = "";
		respuesta = ' ';
	}

	Ejercicio(string pregunta, vector<string> opciones, char respuesta, bool verdadero) {
		this->pregunta = pregunta;
		this->opciones = opciones;
		this->respuesta = respuesta;
	}

	string getPregunta() { return pregunta; }
	vector<string> getOpciones() { return opciones; }
	char getRespuesta() { return respuesta; }

	bool verificar_respuesta(char respuesta_usuario) {
		if (respuesta_usuario == getRespuesta()) return true;
		else { return false; };
	}
};
//Ejercicio..h======================================================================000

//Leccion.h======================================================================000
class Leccion {
private:
	const int ejercicios_por_leccion = 4;
	Cola<Ejercicio> ejercicios;

	GestorArchivoService gestorArchivos;

public:
	Leccion() {}
	~Leccion() {}

	int getNum_ejercicios_por_leccion() { return ejercicios_por_leccion; }

	void agregar_ejercicio_cola(vector<Ejercicio> banco_preguntas) {
		if (banco_preguntas.empty()) {
			return;
		}

		//inicializa el generador de números aleatorios
		random_device rd;
		mt19937 generador(rd());

		//mezcla aleatoriamente el vector de preguntas
		shuffle(banco_preguntas.begin(), banco_preguntas.end(), generador);

		// FIX: Agregamos "&& i < banco_preguntas.size()" para no desbordar la memoria
		for (int i = 0; i < ejercicios_por_leccion && i < banco_preguntas.size(); i++) {
			ejercicios.Agregar_a_cola(banco_preguntas[i]);
		}
	}

	int administrar_cola(char respuesta_usuario) {
		Ejercicio temp = ejercicios.Obtener_front();

		if (!temp.verificar_respuesta(respuesta_usuario)) {
			ejercicios.Agregar_a_cola(temp); //Si responde INCORRECTAMENTE, se vuelve a agregar el ejercicio al final de la cola
			ejercicios.Eliminar_frente();
			return 1;
		}
		else {
			ejercicios.Eliminar_frente(); //Caso contrario, se elimina el ejercicio de la cola
			return 0;
		}
	}

	void cargar_leccion(int indice_leccion, vector<string> nombres_lecciones) {
		vector<vector<string>> tempArchivo = gestorArchivos.leerLineasString(nombres_lecciones[indice_leccion], '|');
		vector<Ejercicio> banco_preguntas;

		if (tempArchivo.empty()) {
			cout << "[SISTEMA] Oye, no pude cargar nada de: " << nombres_lecciones[indice_leccion] << endl;
			system("pause");
			return;
		}

		for (int j = 0; j < tempArchivo.size(); j++) {
			vector<string> ejercicio = tempArchivo[j];

			//Verificamos que la línea tenga la Pregunta + 3 Opciones + 1 Respuesta (5 partes)
			if (ejercicio.size() >= 5 && !ejercicio[4].empty()) {
				Ejercicio temp(ejercicio[0], { ejercicio[1], ejercicio[2], ejercicio[3] }, ejercicio[4][0], true);
				banco_preguntas.push_back(temp);
			}
		}

		agregar_ejercicio_cola(banco_preguntas);
	}

	int ejecutar_leccion() {
		// Obtenemos las dimensiones de la pantalla para el centrado
		int ancho = InterfazConsola::getConsoleWidth();
		int alto = InterfazConsola::getConsoleHeight();
		float propX = 0.35f;
		float propY = 0.25f; // Empezamos a dibujar al 25% de altura

		if (ejercicios.isEmpty()) {
			InterfazConsola::escribirCentrado("No hay ejercicios en la cola.", ancho, alto, 0.5f, 0, InterfazConsola::colorRojo);
			InterfazConsola::gotoxy(ancho / 2 - 10, alto * 0.5f + 2);
			system("pause");
			return -1;
		}

		int ejercicios_erroneos = 0;
		int exp_local = 0;

		// ================= PRIMERA RONDA =================
		for (int i = 0; i < ejercicios_por_leccion; i++) {
			system("cls");

			Ejercicio temp = ejercicios.Obtener_front();

			// Título y Pregunta Centrados
			InterfazConsola::escribirCentrado("--- EJERCICIO " + to_string(i + 1) + " ---", ancho, alto, propY, -2, InterfazConsola::colorAmarillo + InterfazConsola::textoNegrita);
			InterfazConsola::escribirCentrado(temp.getPregunta(), ancho, alto, propY, 1, InterfazConsola::colorVerdeAgua);

			// Opciones alineadas
			vector<string>& temp_opciones = temp.getOpciones();
			for (int j = 0; j < 3; j++) {
				InterfazConsola::escribirEnPantalla(temp_opciones[j], ancho, alto, propX, propY, 4 + j);
			}

			// Ingreso de respuesta
			char op = ' ';
			InterfazConsola::escribirEnPantalla("Escriba su respuesta (a/b/c): ", ancho, alto, propX, propY, 9, InterfazConsola::colorVerde);
			while (true)
			{
				op = _getch();
				// ---> CONVERSIÓN A MINÚSCULA AQUÍ <---				
				op = tolower(op);
				if (op == 'a'|| op == 'b'|| op == 'c')
				{
					cout << op;
					break;
				}
			}

			
			int fallo = administrar_cola(op);
			cin.clear();
			ejercicios_erroneos += fallo;

			// Feedback visual instantáneo
			if (fallo == 0) {
				exp_local += 10;
				// Le mostramos al usuario que ganó 10 puntos por acertar a la primera
				InterfazConsola::escribirCentrado("¡Correcto! (+10 EXP)", ancho, alto, propY, 11, InterfazConsola::colorVerde + InterfazConsola::textoNegrita);
				Sleep(800);
			}
			else {
				InterfazConsola::escribirCentrado("Incorrecto. Se repetira al final.", ancho, alto, propY, 11, InterfazConsola::colorRojo + InterfazConsola::textoNegrita);
				Sleep(1200);
			}
		}

		// ================= PANTALLA DE REPASO =================
		if (ejercicios_erroneos > 0) {
			system("cls");
			InterfazConsola::escribirCentrado("Has respondido mal " + to_string(ejercicios_erroneos) + " ejercicios.", ancho, alto, 0.4f, 0, InterfazConsola::colorRojo);
			InterfazConsola::escribirCentrado("Tienes una segunda oportunidad para completarlos.", ancho, alto, 0.4f, 1, InterfazConsola::colorAmarillo);
			InterfazConsola::gotoxy(ancho / 2 - 15, alto * 0.4f + 3);
			system("pause");
		}

		// ================= SEGUNDA RONDA (REPASO) =================
		int intento_repaso = 1;
		while (!ejercicios.isEmpty()) {
			system("cls");
			Ejercicio temp = ejercicios.Obtener_front();

			InterfazConsola::escribirCentrado("--- REPASO " + to_string(intento_repaso) + " ---", ancho, alto, propY, -2, InterfazConsola::colorRosa + InterfazConsola::textoNegrita);
			InterfazConsola::escribirCentrado(temp.getPregunta(), ancho, alto, propY, 1, InterfazConsola::colorVerdeAgua);

			vector<string>& temp_opciones = temp.getOpciones();
			for (int j = 0; j < 3; j++) {
				InterfazConsola::escribirEnPantalla(temp_opciones[j], ancho, alto, propX, propY, 4 + j);
			}

			char op = ' ';
			InterfazConsola::escribirEnPantalla("Escriba su respuesta (a/b/c): ", ancho, alto, propX, propY, 9, InterfazConsola::colorVerde);
			while (true)
			{
				op = _getch();
				// ---> CONVERSIÓN A MINÚSCULA AQUÍ <---				
				op = tolower(op);
				if (op == 'a' || op == 'b' || op == 'c')
				{
					cout << op;
					break;
				}
			}
			int fallo = administrar_cola(op);

			if (fallo == 0) {
				// ---> AQUI ESTÁ EL CAMBIO <---
				// Sumamos 5 de EXP por lograrlo en el repaso
				exp_local += 5;

				// Y le mostramos visualmente que ganó la mitad de puntos
				InterfazConsola::escribirCentrado("¡Bien hecho! (+5 EXP)", ancho, alto, propY, 11, InterfazConsola::colorVerde + InterfazConsola::textoNegrita);
				Sleep(800);
				intento_repaso++;
			}
			else {
				InterfazConsola::escribirCentrado("Incorrecto. Intentalo de nuevo.", ancho, alto, propY, 11, InterfazConsola::colorRojo + InterfazConsola::textoNegrita);
				Sleep(1200);
			}
		}

		return exp_local;
	}


};
//Leccion.h======================================================================000

//Unidad.h======================================================================000
class Unidad {
private:
	string idioma;
	vector<bool> lecciones_acceso;
	const int lecciones_por_unidad = 2;
	bool unidad_acceso;

public:
	Unidad() {
		idioma = "";
	}
	Unidad(string idioma, bool unidad_acceso) {
		this->idioma = idioma;

		this->lecciones_acceso.push_back(true);
		for (int i = 0; i < this->lecciones_por_unidad; i++) {
			this->lecciones_acceso.push_back(false);
		}
		this->unidad_acceso = unidad_acceso;

	}
	~Unidad() {}

	string getIdioma() { return idioma; }

	void set_leccion_acceso(int indice_leccion) {
		lecciones_acceso[indice_leccion] = true;
	}

	bool get_leccion_acceso(int indice_leccion) {
		return lecciones_acceso[indice_leccion];
	}

	bool get_unidad_acceso() { return unidad_acceso; }

	bool verificar_todas_lecciones_completas() {
		for (bool acceso : lecciones_acceso) {
			if (!acceso) return false;
		}
		return true;
	}
};

//Unidad.h======================================================================000

class Tienda {
public:
	static void intentarComprarEnergia(Persona* p, int ancho, int alto, float propX, float propY) {
		if (p->getMonedaKiwi() >= 1000) {
			p->setEnergiaInfinita();
			InterfazConsola::escribirEnPantalla("¡Compra exitosa! Energia Infinita activada.", ancho, alto, propX, propY, 12, InterfazConsola::colorVerde + InterfazConsola::tNegrita);
		}
		else {
			InterfazConsola::escribirEnPantalla("No tienes suficientes KIWIS (Cuesta 10).", ancho, alto, propX, propY, 12, InterfazConsola::colorRojo);
		}
		Sleep(1500);
	}
};

class Curso {
private:
	string idioma;
	vector<Unidad*> unidades;
public:
	Curso(string id, int cantUnidades) : idioma(id) {
		unidades.push_back(new Unidad(id, true)); // La primera siempre es accesible
		for (int i = 1; i < cantUnidades; i++) {
			unidades.push_back(new Unidad(id, false));
		}
	}
	~Curso() {
		for (auto u : unidades) delete u;
	}
};

class Vocabulario {
private:
	string palabraEsp;
	string palabraIngles;
	string palabraAleman;
	string tipoPalabra;
	string ejemploUso;

public:
	Vocabulario(string es, string en, string al, string tipo, string ej)
		: palabraEsp(es), palabraIngles(en), palabraAleman(al), tipoPalabra(tipo), ejemploUso(ej) {
	}

	string getEsp() { return palabraEsp; }
	string getIng() { return palabraIngles; }
	string getAle() { return palabraAleman; }
	string getTipo() { return tipoPalabra; }
	string getEjemplo() { return ejemploUso; }
};

class OrdenadorAvanzado {
public:
	// 1. QUICK SORT (O(n log n))
	template <typename T>
	static void quickSort(vector<T>& arr, int low, int high, function<bool(T, T)> criterio) {
		if (low < high) {
			T pivot = arr[high];
			int i = (low - 1);
			for (int j = low; j <= high - 1; j++) {
				if (criterio(arr[j], pivot)) {
					i++;
					swap(arr[i], arr[j]);
				}
			}
			swap(arr[i + 1], arr[high]);
			int pi = i + 1;
			quickSort(arr, low, pi - 1, criterio);
			quickSort(arr, pi + 1, high, criterio);
		}
	}

	// 2. MERGE SORT (O(n log n))
	template <typename T>
	static void merge(vector<T>& arr, int l, int m, int r, function<bool(T, T)> criterio) {
		int n1 = m - l + 1; int n2 = r - m;
		vector<T> L(n1), R(n2);
		for (int i = 0; i < n1; i++) L[i] = arr[l + i];
		for (int j = 0; j < n2; j++) R[j] = arr[m + 1 + j];
		int i = 0, j = 0, k = l;
		while (i < n1 && j < n2) {
			if (criterio(L[i], R[j])) { arr[k] = L[i]; i++; }
			else { arr[k] = R[j]; j++; }
			k++;
		}
		while (i < n1) { arr[k] = L[i]; i++; k++; }
		while (j < n2) { arr[k] = R[j]; j++; k++; }
	}

	template <typename T>
	static void mergeSort(vector<T>& arr, int l, int r, function<bool(T, T)> criterio) {
		if (l >= r) return;
		int m = l + (r - l) / 2;
		mergeSort(arr, l, m, criterio);
		mergeSort(arr, m + 1, r, criterio);
		merge(arr, l, m, r, criterio);
	}

	// 3. SHELL SORT
	template <typename T>
	static void shellSort(vector<T>& arr, function<bool(T, T)> criterio) {
		int n = arr.size();
		for (int gap = n / 2; gap > 0; gap /= 2) {
			for (int i = gap; i < n; i += 1) {
				T temp = arr[i];
				int j;
				for (j = i; j >= gap && !criterio(arr[j - gap], temp); j -= gap) {
					arr[j] = arr[j - gap];
				}
				arr[j] = temp;
			}
		}
	}

	// 4. HEAP SORT
	template <typename T>
	static void heapify(vector<T>& arr, int n, int i, function<bool(T, T)> criterio) {
		int masGrande = i; int izq = 2 * i + 1; int der = 2 * i + 2;
		if (izq < n && !criterio(arr[izq], arr[masGrande])) masGrande = izq;
		if (der < n && !criterio(arr[der], arr[masGrande])) masGrande = der;
		if (masGrande != i) {
			swap(arr[i], arr[masGrande]);
			heapify(arr, n, masGrande, criterio);
		}
	}

	template <typename T>
	static void heapSort(vector<T>& arr, function<bool(T, T)> criterio) {
		int n = arr.size();
		for (int i = n / 2 - 1; i >= 0; i--) heapify(arr, n, i, criterio);
		for (int i = n - 1; i > 0; i--) {
			swap(arr[0], arr[i]);
			heapify(arr, i, 0, criterio);
		}
	}

	// 5. TIM SORT (Híbrido)
	template <typename T>
	static void timSort(vector<T>& arr, function<bool(T, T)> criterio) {
		int n = arr.size();
		const int RUN = 32;
		for (int i = 0; i < n; i += RUN) {
			int right = min((i + 31), (n - 1));
			for (int j = i + 1; j <= right; j++) {
				T temp = arr[j];
				int k = j - 1;
				while (k >= i && criterio(temp, arr[k])) { arr[k + 1] = arr[k]; k--; }
				arr[k + 1] = temp;
			}
		}
		for (int size = RUN; size < n; size = 2 * size) {
			for (int left = 0; left < n; left += 2 * size) {
				int mid = left + size - 1;
				int right = min((left + 2 * size - 1), (n - 1));
				if (mid < right) OrdenadorAvanzado::merge(arr, left, mid, right, criterio);
			}
		}
	}

	// 6. COUNTING SORT (Solo para números enteros)
	template <typename T>
	static void countingSort(vector<T>& arr, function<int(T)> obtenerAtributo) {
		if (arr.empty()) return;
		int maxVal = obtenerAtributo(arr[0]);
		for (T p : arr) {
			if (obtenerAtributo(p) > maxVal) maxVal = obtenerAtributo(p);
		}
		vector<int> count(maxVal + 1, 0);
		vector<T> output(arr.size());
		for (T p : arr) count[obtenerAtributo(p)]++;
		for (int i = 1; i <= maxVal; i++) count[i] += count[i - 1];
		for (int i = arr.size() - 1; i >= 0; i--) {
			int atributo = obtenerAtributo(arr[i]);
			output[count[atributo] - 1] = arr[i];
			count[atributo]--;
		}
		for (int i = 0; i < arr.size(); i++) arr[i] = output[i];
	}
};
class ItemTienda {
private:
	string nombre;
	int precio;
	int popularidad;
	int valorBeneficio;  // Cantidad de Energía o Experiencia que otorga
	int nivelRequerido;
	int rareza;
	int tipoBeneficio;   // 1 = Energía, 2 = Experiencia

public:
	ItemTienda(string n, int p, int pop, int val, int nr, int r, int tipo)
		: nombre(n), precio(p), popularidad(pop), valorBeneficio(val), nivelRequerido(nr), rareza(r), tipoBeneficio(tipo) {
	}

	string getNombre() { return nombre; }
	int getPrecio() { return precio; }
	int getPopularidad() { return popularidad; }
	int getValorBeneficio() { return valorBeneficio; }
	int getNivel() { return nivelRequerido; }
	int getRareza() { return rareza; }
	int getTipoBeneficio() { return tipoBeneficio; }

	string getRarezaString() {
		if (rareza == 1) return "Comun";
		if (rareza == 2) return "Raro";
		if (rareza == 3) return "Epico";
		return "Legendario";
	}

	string getNombreBeneficio() {
		if (tipoBeneficio == 1) return "Energia";
		return "Experiencia";
	}
};
class Ranking {
public:
	// Algoritmo de desordenamiento de Fisher-Yates (Para la opción aleatoria)
	static void fisherYates(vector<Persona*>& A) {
		int n = A.size();
		for (int i = n - 1; i > 0; i--) {
			int j = rand() % (i + 1);
			swap(A[i], A[j]);
		}
	}
	static void mostrarRanking(ArbolAVL<Persona*>& RANKING_GLOBAL, Persona*& PERSONA_actual, int ancho, int alto) {

		// Variables de control para la función Lambda
		int puestoActual = 1;
		bool dentroDelTop = false;
		int miPuesto = -1;

		// 1. Recorremos el árbol de MAYOR a MENOR experiencia.
		// La recursividad máxima será de ~16 niveles (Altura del árbol), cero riesgo de StackOverflow
		RANKING_GLOBAL.procesarRanking([&](Persona* actual) {

			// Mientras estemos en los primeros 5 nodos, dibujamos el Top 5
			if (puestoActual <= 5) {

				// Para mantener tu misma coordenada Y que usaba la variable 'i' (del 0 al 4)
				int i = puestoActual - 1;

				if (actual == PERSONA_actual) {
					dentroDelTop = true;
					miPuesto = puestoActual; // Guardamos el puesto real

					InterfazConsola::escribirEnPantalla("TU PUESTO <[ " + to_string(puestoActual) + " ]> : " + actual->getNombreUsuario(), ancho, alto, 0.45f, i * 0.1f + 0.25f, 0, InterfazConsola::colorAzul);
					InterfazConsola::escribirEnPantalla("EXP : " + to_string(actual->getExperiencia()), ancho, alto, 0.45f, i * 0.1f + 0.25f, 1, InterfazConsola::colorAzul);
					InterfazConsola::escribirEnPantalla("IDIOMA: " + actual->getIdiomas(), ancho, alto, 0.45f, i * 0.1f + 0.25f, 2, InterfazConsola::colorAzul);
				}
				else {
					InterfazConsola::escribirEnPantalla("TOP <[ " + to_string(puestoActual) + " ]> : " + actual->getNombreUsuario(), ancho, alto, 0.45f, i * 0.1f + 0.25f, 0, InterfazConsola::colorVerdeAgua);
					InterfazConsola::escribirEnPantalla("EXP : " + to_string(actual->getExperiencia()), ancho, alto, 0.45f, i * 0.1f + 0.25f, 1, InterfazConsola::colorVerdeAgua);
					InterfazConsola::escribirEnPantalla("IDIOMA: " + actual->getIdiomas(), ancho, alto, 0.45f, i * 0.1f + 0.25f, 2, InterfazConsola::colorVerdeAgua);
				}
			}
			// 2. Si ya pasamos el top 5, el árbol sigue recorriendo en silencio para encontrar tu puesto exacto
			else if (actual == PERSONA_actual) {
				miPuesto = puestoActual;
			}

			puestoActual++; // Aumentamos el contador para evaluar el siguiente nodo
			});

		// 3. Si no está en el Top 5, lo mostramos abajo (Exactamente tu misma lógica visual)
		if (!dentroDelTop && PERSONA_actual != nullptr && miPuesto != -1) {

			// Dibujamos un separador
			InterfazConsola::escribirEnPantalla("-------------------------------------------------", ancho, alto, 0.40f, 5 * 0.1f + 0.25f, 0, InterfazConsola::colorAmarillo);

			// Dibujamos la posición actual del usuario (usamos el índice 6 para bajar más en la Y)
			InterfazConsola::escribirEnPantalla("TU PUESTO <[ " + to_string(miPuesto) + " ]> : " + PERSONA_actual->getNombreUsuario(), ancho, alto, 0.45f, 6 * 0.1f + 0.25f, 0);
			InterfazConsola::escribirEnPantalla("EXP : " + to_string(PERSONA_actual->getExperiencia()), ancho, alto, 0.45f, 6 * 0.1f + 0.25f, 1);
			InterfazConsola::escribirEnPantalla("IDIOMA: " + PERSONA_actual->getIdiomas(), ancho, alto, 0.45f, 6 * 0.1f + 0.25f, 2);
		}

		InterfazConsola::escribirEnPantalla("PRESIONE [7] PARA LISTA PERSONALIZADA", ancho, alto, 0.1f, 0.5f, 0, InterfazConsola::colorPlomo);
	}
	
	static void listarPersonalizado(ListaDoble<Persona*>& PERSONAS_lista, int ancho, int alto) {
		Console::Clear();
		int op = -1;

		float propX = 0.35f;
		float propY = 0.3f;
		// =========================================================================
		// NUEVA FUNCIÓN LAMBDA: Paginación Inteligente
		// =========================================================================
		auto imprimirPaginado = [&](string titulo, vector<Persona*>& resultados, int tipoExp) {
			int totalResultados = resultados.size();
			int pageSize = 40; // Límite de usuarios por página

			// Si no hay resultados, asumimos 1 página vacía. Si hay, dividimos y redondeamos hacia arriba
			int totalPaginas = (totalResultados == 0) ? 1 : (totalResultados + pageSize - 1) / pageSize;
			int paginaActual = 1;

			while (true) {
				Console::Clear();
				InterfazConsola::escribirCentrado("=== " + titulo + " ===", ancho, alto, 0.10f, 0, InterfazConsola::colorRosa);

				if (totalResultados == 0) {
					InterfazConsola::escribirCentrado("No hay usuarios que cumplan el filtro.", ancho, alto, 0.3f, 0, InterfazConsola::colorRojo);
				}
				else {
					// Calculamos qué usuarios mostrar en esta página específica
					int inicio = (paginaActual - 1) * pageSize;
					int fin = min(inicio + pageSize, totalResultados);
					int lineaY = 0;

					for (int i = inicio; i < fin; i++) {
						Persona* p = resultados[i];
						int expMostrar = (tipoExp == 1) ? p->getExperienciaIngles() : (tipoExp == 2) ? p->getExperienciaAleman() : p->getExperiencia();

						string texto = to_string(i + 1) + ". " + p->getNombreUsuario() + " | EXP: " + to_string(expMostrar) + " | Cursos: " + p->getIdiomas();

						// Imprimimos con espacio simple (lineaY) para que quepan 20 usuarios sin deformar la pantalla
						InterfazConsola::escribirEnPantalla(texto, ancho, alto, 0.25f, 0.15f, lineaY, InterfazConsola::colorVerdeAgua);
						lineaY++;
					}
				}

				// ================= PIE DE PÁGINA DINÁMICO =================
				if (totalPaginas > 1) {
					// Si hay MÁS de 20, habilitamos la información de navegación
					InterfazConsola::escribirCentrado("< Pagina " + to_string(paginaActual) + " de " + to_string(totalPaginas) + " >", ancho, alto, 0.85f, 0, InterfazConsola::colorAmarillo);
					InterfazConsola::escribirCentrado("Usa <- IZQ y DER -> para navegar | ESC para volver", ancho, alto, 0.90f, 0, InterfazConsola::colorPlomo);
				}
				else {
					// Si hay 20 o MENOS, solo mostramos la opción de salir
					InterfazConsola::escribirCentrado("Presiona ESC para volver", ancho, alto, 0.90f, 0, InterfazConsola::colorPlomo);
				}

				// ================= CAPTURA DE TECLAS =================
				int tecla = _getch();
				if (tecla == 224 || tecla == 0) {
					tecla = _getch(); // Captura de tecla extendida (Flechas)
					// SOLO permitimos navegar si hay más de 1 página
					if (totalPaginas > 1) {
						if (tecla == DERECHA && paginaActual < totalPaginas) paginaActual++;
						else if (tecla == IZQUIERDA && paginaActual > 1) paginaActual--;
					}
				}
				else if (tecla == ESC) {
					Console::Clear();
					break; // Salimos de la paginación y volvemos al sub-menú
				}
			}
			};

		// Función Lambda auxiliar para guardar los usuarios en un vector antes de enviarlos a paginar
		auto filtrarUsuarios = [&](function<bool(Persona*)> filtro) {
			vector<Persona*> temp;
			for (auto p : PERSONAS_lista) {
				if (filtro(p)) temp.push_back(p);
			}
			return temp;
			};

		auto menu = [&]() {
			InterfazConsola::escribirEnPantalla("[1] LISTAR TODOS LOS USUARIOS ALEATORIOS:", ancho, alto, propX, propY, 0, InterfazConsola::colorAmarillo);
			InterfazConsola::escribirEnPantalla("[2] LISTAR POR EXP E IDIOMA ALEMAN:", ancho, alto, propX, propY, 1, InterfazConsola::colorAmarillo);
			InterfazConsola::escribirEnPantalla("[3] LISTAR POR EXP E IDIOMA INGLES:", ancho, alto, propX, propY, 2, InterfazConsola::colorAmarillo);
			InterfazConsola::escribirEnPantalla("[4] LISTAR POR EXP E IDIOMA INGLES/ALEMAN:", ancho, alto, propX, propY, 3, InterfazConsola::colorAmarillo);
			InterfazConsola::escribirEnPantalla("[5] LISTAR POR ORDEN ALFABETICO:", ancho, alto, propX, propY, 4, InterfazConsola::colorAmarillo);
			InterfazConsola::escribirEnPantalla("[0] VOLVER ATRAS/EXIT:", ancho, alto, propX, propY, 5, InterfazConsola::colorAmarillo);
			InterfazConsola::escribirEnPantalla("SELECCIONA UNA OPCION: ", ancho, alto, propX, propY, 6, InterfazConsola::colorAmarillo);
			do
			{
				cin >> op;
			} while (op < 0 || op > 5);
			return op;
			};

		while (true) {
			Console::Clear(); // Limpiamos la pantalla siempre que volvemos al menú de listas
			switch (menu()) {
			case 0:
				return;
			case 1: { // Aleatorio
				// Obtenemos todos, desordenamos, e imprimimos
				vector<Persona*> temp = filtrarUsuarios([](Persona* p) { return true; });
				fisherYates(temp);
				imprimirPaginado("LISTA ALEATORIA", temp, 0);
				break;
			}
			case 2: { // QuickSort + Alemán
				vector<Persona*> temp = filtrarUsuarios([](Persona* p) { return p->getAlemanActivo_o_no(); });

				// 2. Ordenar el vector con QuickSort recursivo
				if (!temp.empty()) {
					PERSONAS_lista.quickSortVector(temp, 0, temp.size() - 1, [](Persona* a, Persona* b) {
						return a->getExperienciaAleman() > b->getExperienciaAleman();
						});
				}

				// 3. Imprimir
				imprimirPaginado("TOPS EN ALEMAN", temp, 2);
				break;
			}
			case 3: { // ShellSort + Inglés
				vector<Persona*> temp = filtrarUsuarios([](Persona* p) { return p->getInglesActivo_o_no(); });

				if (!temp.empty()) {
					PERSONAS_lista.shellSortVector(temp, [](Persona* a, Persona* b) {
						return a->getExperienciaIngles() > b->getExperienciaIngles();
						});
				}

				imprimirPaginado("TOPS EN INGLES", temp, 1);
				break;
			}
			case 4: { // MergeSort + Ambos
				vector<Persona*> temp = filtrarUsuarios([](Persona* p) {
					return p->getAlemanActivo_o_no() && p->getInglesActivo_o_no();
					});

				if (!temp.empty()) {
					PERSONAS_lista.mergeSortVector(temp, 0, temp.size() - 1, [](Persona* a, Persona* b) {
						return a->getExperiencia() > b->getExperiencia();
						});
				}

				imprimirPaginado("TOPS BILINGUES (AMBOS IDIOMAS)", temp, 0);
				break;

				/*PERSONAS_lista.ordenar([](Persona* a, Persona* b) { return a->getExperiencia() > b->getExperiencia(); });
				vector<Persona*> temp = filtrarUsuarios([](Persona* p) { return p->getAlemanActivo_o_no() && p->getInglesActivo_o_no(); });
				imprimirPaginado("TOPS BILINGUES (AMBOS IDIOMAS)", temp, 0);
				break;*/
			}
			case 5: { // Alfabético
				vector<Persona*> temp = filtrarUsuarios([](Persona* p) { return true; });

				// Los ordenamos alfabéticamente con QuickSort
				if (!temp.empty()) {
					PERSONAS_lista.quickSortVector(temp, 0, temp.size() - 1, [](Persona* a, Persona* b) {
						return a->getNombreUsuario() < b->getNombreUsuario();
						});
				}

				imprimirPaginado("ORDEN ALFABETICO (A-Z)", temp, 0);
				break;
			}
			}
		}
	};
};
class KiwilingoApp {
private:
	ListaDoble<Persona*> PERSONAS_lista;
	HashTable<Persona*> PERSONAS_hash;
	ArbolAVL<Persona*> RANKING_GLOBAL;
	Persona* PERSONA_actual = nullptr;
	Curso* cursoIngles;
	Curso* cursoAleman;
	Leccion* leccion;
	Pila<string> historial_ventanas;
	const int unidades_por_idioma = 2;
	const string ARCHIVO_PERSONAS = "Personas.txt";
	vector<string> nombres_leccion_EN = { "EN_Leccion_1.1.txt" , "EN_Leccion_1.2.txt" , "EN_Leccion_2.1.txt", "EN_Leccion_2.2.txt" };
	vector<string> nombres_leccion_AL = { "AL_Leccion_1.1.txt" , "AL_Leccion_1.2.txt" , "AL_Leccion_2.1.txt", "AL_Leccion_2.2.txt" };
	vector<ItemTienda*> CATALOGO_TIENDA;
	ArbolAVL<ItemTienda*> ARBOL_TIENDA_OFERTAS;
	// ==================================================
	// NUEVAS VARIABLES PARA EL DICCIONARIO HASH
	// ==================================================
	HashTable<Vocabulario*> DICCIONARIO_GLOBAL;
	ArbolBinario<Vocabulario*> GLOSARIO_ARBOL;
	const string ARCHIVO_DICCIONARIO = "Diccionario.txt";
	Grafo<Persona*> COMUNIDAD_GRAFO;
	const string ARCHIVO_COMUNIDAD = "Comunidad.txt"; // <--- NUEVA CONSTANTE

	// 1. CARGAR DICCIONARIO DESDE TXT
	void cargarDiccionario() {
		GestorArchivoService gestor;
		// Leer el archivo e indexar en la Tabla Hash en memoria
		vector<vector<string>> datos = gestor.leerLineasString(ARCHIVO_DICCIONARIO, '|');
		for (auto fila : datos) {
			if (fila.size() >= 5) {
				Vocabulario* v = new Vocabulario(fila[0], fila[1], fila[2], fila[3], fila[4]);
				DICCIONARIO_GLOBAL.insertar(fila[0], v); // Inserción veloz
				GLOSARIO_ARBOL.insertar(fila[0], v);
			}
		}
	}

	// 2. VENTANA DEL DICCIONARIO INTERACTIVO
	void abrirDiccionarioInteractivo() {
		int ancho = InterfazConsola::getConsoleWidth();
		int alto = InterfazConsola::getConsoleHeight();

		while (true) {
			Console::Clear();
			InterfazConsola::escribirCentrado("==== DICCIONARIO BILINGUE ====", ancho, alto, 0.15f, 0, InterfazConsola::colorCian + InterfazConsola::tNegrita);
			InterfazConsola::escribirCentrado("Busqueda instantanea y Ordenamiento A-Z ", ancho, alto, 0.20f, 0, InterfazConsola::colorPlomo);

			InterfazConsola::escribirCentrado("Escriba una palabra en ESPANOL para buscarla.", ancho, alto, 0.35f, 0, InterfazConsola::colorAmarillo);

			// Instrucción para el Glosario
			InterfazConsola::escribirCentrado("Tambien puedes ingresar '1' para ver el GLOSARIO COMPLETO (A-Z) o '0' para salir.", ancho, alto, 0.40f, 0, InterfazConsola::colorPlomo);

			InterfazConsola::gotoxy(ancho / 2 - 10, alto * 0.45f);
			string busqueda;
			cin >> busqueda;

			if (busqueda == "0") break;

			// ========================================================
			// LÓGICA: MOSTRAR GLOSARIO USANDO EL ÁRBOL BINARIO
			// ========================================================
			if (busqueda == "1") {
				vector<Vocabulario*> listaOrdenada;

				// Recolectamos las palabras In-Order (De la A a la Z)
				GLOSARIO_ARBOL.recorrerInOrder([&](Vocabulario* v) {
					listaOrdenada.push_back(v);
					});

				// PAGINACIÓN CONFIGURADA A 30 ELEMENTOS
				int pageSize = 30; // <--- AQUÍ ESTÁ EL CAMBIO A 30
				int totalPaginas = (listaOrdenada.size() + pageSize - 1) / pageSize;
				int paginaActual = 1;

				while (true) {
					Console::Clear();
					InterfazConsola::escribirCentrado("=== GLOSARIO COMPLETO (ORDEN A-Z) ===", ancho, alto, 0.05f, 0, InterfazConsola::colorRosa);

					int inicio = (paginaActual - 1) * pageSize;
					int fin = min(inicio + pageSize, (int)listaOrdenada.size());
					int lineaY = 0;

					// Ajustamos la posición Y (0.10f) para que quepan las 30 palabras sin desbordar
					for (int i = inicio; i < fin; i++) {
						Vocabulario* v = listaOrdenada[i];
						string texto = v->getEsp() + " -> " + v->getIng() + " / " + v->getAle() + " (" + v->getTipo() + ")";
						InterfazConsola::escribirEnPantalla(texto, ancho, alto, 0.25f, 0.10f, lineaY++, InterfazConsola::colorVerdeAgua);
					}

					InterfazConsola::escribirCentrado("< Pagina " + to_string(paginaActual) + " de " + to_string(totalPaginas) + " >", ancho, alto, 0.90f, -1, InterfazConsola::colorAmarillo);
					InterfazConsola::escribirCentrado("Usa <- IZQ y DER -> para navegar | ESC para volver", ancho, alto, 0.90f, 1, InterfazConsola::colorPlomo);

					int tecla = _getch();
					if (tecla == 224 || tecla == 0) {
						tecla = _getch();
						if (tecla == DERECHA && paginaActual < totalPaginas) paginaActual++;
						else if (tecla == IZQUIERDA && paginaActual > 1) paginaActual--;
					}
					else if (tecla == ESC) break;
				}
				continue; // Vuelve a recargar el menú del diccionario
			}
			// ========================================================

			// Convertir a minúsculas para coincidir exactamente con las claves de la Hash
			for (auto& c : busqueda) c = tolower(c);

			// Búsqueda directa sin recorrer listas (HashTable)
			Vocabulario* resultado = DICCIONARIO_GLOBAL.buscar(busqueda);

			if (resultado != nullptr) {
				vector<string> tarjeta = {
					"........................................",
					" ESPANOL: " + resultado->getEsp(),
					" INGLES : " + resultado->getIng(),
					" ALEMAN : " + resultado->getAle(),
					" TIPO   : " + resultado->getTipo(),
					" EJEMPLO: " + resultado->getEjemplo(),
					"........................................"
				};
				InterfazConsola::dibujarArteASCII(tarjeta, InterfazConsola::colorVerdeAgua, 0, 4, ancho, alto);
				InterfazConsola::escribirCentrado("Presiona una tecla para buscar otra palabra o salir", ancho, alto, 0.85f, 0, InterfazConsola::colorPlomo);
				system("pause > 0");
			}
			else {
				InterfazConsola::escribirCentrado("Palabra no encontrada en la base de datos.", ancho, alto, 0.50f, 0, InterfazConsola::colorRojo);
				InterfazConsola::escribirCentrado("Deseas sugerir esta palabra para futuras actualizaciones? (s/n)", ancho, alto, 0.55f, 0, InterfazConsola::colorAmarillo);
				char sug = _getch();
				if (tolower(sug) == 's') {
					ofstream archivo("Sugerencias_Diccionario.txt", ios::app);
					if (archivo.is_open()) {
						archivo << busqueda << endl;
						archivo.close();
					}
					InterfazConsola::escribirCentrado("¡Sugerencia guardada exitosamente!", ancho, alto, 0.65f, 0, InterfazConsola::colorVerde);
					Sleep(1000);
				}
			}
		}
	}

	void abrirComunidadInteractiva() {
		int ancho = InterfazConsola::getConsoleWidth();
		int alto = InterfazConsola::getConsoleHeight();

		// Si es la primera vez que el usuario actual entra, lo agregamos como vértice por seguridad
		COMUNIDAD_GRAFO.insertarVertice(PERSONA_actual);

		// =========================================================================
		// NUEVA FUNCIÓN LAMBDA: Paginación para Amigos y Sugerencias
		// =========================================================================
		auto mostrarListaPaginada = [&](string titulo, vector<Persona*>& resultados) {
			int totalResultados = resultados.size();
			int pageSize = 20; // Límite de 20 usuarios por página
			int totalPaginas = (totalResultados == 0) ? 1 : (totalResultados + pageSize - 1) / pageSize;
			int paginaActual = 1;

			while (true) {
				Console::Clear();
				InterfazConsola::escribirCentrado("=== " + titulo + " ===", ancho, alto, 0.10f, 0, InterfazConsola::colorRosa + InterfazConsola::tNegrita);

				if (totalResultados == 0) {
					InterfazConsola::escribirCentrado("La lista esta vacia.", ancho, alto, 0.3f, 0, InterfazConsola::colorRojo);
				}
				else {
					int inicio = (paginaActual - 1) * pageSize;
					int fin = min(inicio + pageSize, totalResultados);
					int lineaY = 0;

					for (int i = inicio; i < fin; i++) {
						Persona* p = resultados[i];
						string texto = to_string(i + 1) + ". " + p->getNombreUsuario() + " | EXP: " + to_string(p->getExperiencia()) + " | Idiomas: " + p->getIdiomas();
						InterfazConsola::escribirEnPantalla(texto, ancho, alto, 0.30f, 0.15f, lineaY, InterfazConsola::colorVerdeAgua);
						lineaY++;
					}
				}

				// ================= PIE DE PÁGINA =================
				if (totalPaginas > 1) {
					InterfazConsola::escribirCentrado("< Pagina " + to_string(paginaActual) + " de " + to_string(totalPaginas) + " >", ancho, alto, 0.85f, 0, InterfazConsola::colorAmarillo);
					InterfazConsola::escribirCentrado("Usa <- IZQ y DER -> para navegar | ESC para volver", ancho, alto, 0.90f, 0, InterfazConsola::colorPlomo);
				}
				else {
					InterfazConsola::escribirCentrado("Presiona ESC para volver", ancho, alto, 0.90f, 0, InterfazConsola::colorPlomo);
				}

				// ================= CAPTURA DE TECLAS =================
				int tecla = _getch();
				if (tecla == 224 || tecla == 0) {
					tecla = _getch(); // Captura de tecla extendida
					if (totalPaginas > 1) {
						if (tecla == DERECHA && paginaActual < totalPaginas) paginaActual++;
						else if (tecla == IZQUIERDA && paginaActual > 1) paginaActual--;
					}
				}
				else if (tecla == ESC) {
					break; // Salimos del paginado
				}
			}
			};
		// =========================================================================

		while (true) {
			Console::Clear();
			InterfazConsola::escribirCentrado("==== COMUNIDAD KIWI (RED SOCIAL) ====", ancho, alto, 0.15f, 0, InterfazConsola::colorRosa + InterfazConsola::tNegrita);
			InterfazConsola::escribirCentrado("Conectate con estudiantes de todo el mundo mediante Grafos", ancho, alto, 0.20f, 0, InterfazConsola::colorPlomo);

			// 1. Mostrar MIS AMIGOS
			vector<Persona*> misAmigos = COMUNIDAD_GRAFO.obtenerAmigos(PERSONA_actual);
			InterfazConsola::escribirEnPantalla("TUS AMIGOS ACTUALES (" + to_string(misAmigos.size()) + "):", ancho, alto, 0.2f, 0.3f, 0, InterfazConsola::colorVerdeAgua);

			int lineaY = 2;
			if (misAmigos.empty()) {
				InterfazConsola::escribirEnPantalla("Aun no tienes amigos agregados.", ancho, alto, 0.2f, 0.3f, lineaY, InterfazConsola::colorRojo);
			}
			else {
				for (int i = 0; i < misAmigos.size() && i < 10; i++) { // Mostramos max 10
					InterfazConsola::escribirEnPantalla("- " + misAmigos[i]->getNombreUsuario() + " (EXP: " + to_string(misAmigos[i]->getExperiencia()) + ")", ancho, alto, 0.2f, 0.3f, lineaY++, InterfazConsola::colorAmarillo);
				}
				// Botón "Ver todos los amigos"
				InterfazConsola::escribirEnPantalla("Ver todos los amigos [3]", ancho, alto, 0.2f, 0.3f, lineaY + 1, InterfazConsola::colorAzul + InterfazConsola::tSubrayado);
			}

			// 2. Mostrar SUGERENCIAS DE AMIGOS (Ejecuta el BFS)
			InterfazConsola::escribirEnPantalla("SUGERENCIAS (Amigos de tus amigos):", ancho, alto, 0.6f, 0.3f, 0, InterfazConsola::colorVerdeAgua);

			auto compararPersonas = [](Persona* a, Persona* b) { return a->getNombreUsuario() == b->getNombreUsuario(); };
			vector<Persona*> sugerencias = COMUNIDAD_GRAFO.sugerirAmigosBFS(PERSONA_actual, compararPersonas);

			lineaY = 2;
			if (sugerencias.empty()) {
				InterfazConsola::escribirEnPantalla("No hay sugerencias en este momento.", ancho, alto, 0.6f, 0.3f, lineaY, InterfazConsola::colorRojo);
			}
			else {
				for (int i = 0; i < sugerencias.size() && i < 10; i++) {
					InterfazConsola::escribirEnPantalla("-> " + sugerencias[i]->getNombreUsuario(), ancho, alto, 0.6f, 0.3f, lineaY++, InterfazConsola::colorCian);
				}
				// Botón "Ver todas las sugerencias"
				InterfazConsola::escribirEnPantalla("Ver todas las sugerencias [8]", ancho, alto, 0.6f, 0.3f, lineaY + 1, InterfazConsola::colorAzul + InterfazConsola::tSubrayado);
			}

			InterfazConsola::escribirCentrado("¿Deseas agregar a alguien? Escribe su nombre (o '0' para volver):", ancho, alto, 0.70f, 0, InterfazConsola::colorVerde);

			// Instrucción adicional
			InterfazConsola::escribirCentrado("Tambien puedes ingresar '3' o '8' para abrir las listas completas.", ancho, alto, 0.73f, 0, InterfazConsola::colorPlomo);

			InterfazConsola::gotoxy(ancho / 2 - 10, alto * 0.76f);
			string buscarAmigo;
			cin >> buscarAmigo;

			// ================= INTERCEPTAR COMANDOS =================
			if (buscarAmigo == "0") {
				break;
			}
			else if (buscarAmigo == "3") {
				mostrarListaPaginada("LISTA COMPLETA DE AMIGOS", misAmigos);
				continue; // Vuelve a recargar la pantalla principal de la comunidad
			}
			else if (buscarAmigo == "8") {
				mostrarListaPaginada("LISTA COMPLETA DE SUGERENCIAS", sugerencias);
				continue; // Vuelve a recargar la pantalla principal de la comunidad
			}

			// Si no fue ninguno de los comandos especiales, buscamos a la persona
			Persona* nuevoAmigo = PERSONAS_hash.buscar(buscarAmigo);

			if (nuevoAmigo != nullptr && nuevoAmigo != PERSONA_actual) {
				COMUNIDAD_GRAFO.insertarArista(PERSONA_actual, nuevoAmigo);
				guardarComunidad();
				InterfazConsola::escribirCentrado("!" + nuevoAmigo->getNombreUsuario() + " y tu ahora son amigos!", ancho, alto, 0.85f, 0, InterfazConsola::colorVerde + InterfazConsola::tNegrita);
			}
			else {
				InterfazConsola::escribirCentrado("Usuario no encontrado, invalido o ingresaste un comando incorrecto.", ancho, alto, 0.85f, 0, InterfazConsola::colorRojo);
			}
			Sleep(1500);
		}
	}

	void guardarPersonas() {
		GestorArchivoService gestor;
		vector<string> lineasGuardar;
		for (auto persona : PERSONAS_lista) {
			lineasGuardar.push_back(persona->serializar());
		}
		gestor.guardarLineas(ARCHIVO_PERSONAS, { lineasGuardar }, '\n');
	}

	void cargarPersonas() {
		GestorArchivoService gestor;
		if (gestor.archivoExiste(ARCHIVO_PERSONAS)) {
			vector<vector<string>> datosArchivo = gestor.leerLineasString(ARCHIVO_PERSONAS, '|');
			for (vector<string> fila : datosArchivo) {
				Persona* nuevaPersona = new Persona();
				nuevaPersona->deserializar(fila);
				PERSONAS_lista.agregaFinal(nuevaPersona);
				PERSONAS_hash.insertar(nuevaPersona->getNombreUsuario(), nuevaPersona);
				RANKING_GLOBAL.insertar(nuevaPersona->getExperiencia(), nuevaPersona);
			}
		}
	}

	void guardarComunidad() {
		GestorArchivoService gestor;
		// Lambda para extraer el nombre de usuario de los nodos del Grafo
		auto getNombre = [](Persona* p) { return p->getNombreUsuario(); };

		vector<vector<string>> datos = COMUNIDAD_GRAFO.obtenerConexiones(getNombre);
		gestor.guardarLineas(ARCHIVO_COMUNIDAD, datos, '|');
	}

	void cargarComunidad() {
		GestorArchivoService gestor;
		if (gestor.archivoExiste(ARCHIVO_COMUNIDAD)) {
			vector<vector<string>> datosArchivo = gestor.leerLineasString(ARCHIVO_COMUNIDAD, '|');
			for (vector<string> fila : datosArchivo) {
				if (fila.size() >= 2) {
					// Usamos la Hash Table para encontrar a los usuarios en O(1)
					Persona* p1 = PERSONAS_hash.buscar(fila[0]);
					Persona* p2 = PERSONAS_hash.buscar(fila[1]);

					if (p1 != nullptr && p2 != nullptr) {
						COMUNIDAD_GRAFO.insertarArista(p1, p2);
					}
				}
			}
		}
	}

	void inyectarUsuariosPrueba() {
		vector<string> usuariosBase = {
			"NEYER", "JUAN", "MARIA", "SATO", "PEPE", "ANITA",
			"CARLOS", "LAURA", "JULIAN", "SOFIA", "MATHEO", "ROBERTO",
			"DIEGO", "VALENTINA", "LUCAS", "CAMILA"
		};

		random_device rd;
		mt19937 generador(rd());
		uniform_int_distribution<int> distribucionNombres(0, usuariosBase.size() - 1);
		uniform_int_distribution<int> distribucionExp(10, 200);
		uniform_int_distribution<int> distribucionIdiomas(1, 3);

		// Variable centralizada para controlar la cantidad de usuarios
		int TOTAL_USUARIOS = 5000;

		// ==========================================
		// FASE 1: CREACIÓN E INYECCIÓN DE DATOS
		// ==========================================
		for (uint i = 1; i <= TOTAL_USUARIOS; i++)
		{
			int indiceAleatorio = distribucionNombres(generador);
			string nombreUnico = usuariosBase[indiceAleatorio] + "_" + to_string(i);

			Persona* nuevaPersona = new Persona(nombreUnico, "12345");
			int opcionIdioma = distribucionIdiomas(generador);

			if (opcionIdioma == 1 || opcionIdioma == 3) {
				nuevaPersona->setActivarIngles();
				nuevaPersona->setActivarUnidadInglesPorNumero(1);
				nuevaPersona->setActivarLeccionInglesPorNumero(1);
				nuevaPersona->setAgregarExperienciaIngles(distribucionExp(generador));
			}
			if (opcionIdioma == 2 || opcionIdioma == 3) {
				nuevaPersona->setActivarAleman();
				nuevaPersona->setActivarUnidadAlemanPorNumero(1);
				nuevaPersona->setActivarLeccionAlemanPorNumero(1);
				nuevaPersona->setAgregarExperienciaAleman(distribucionExp(generador) + 40);
			}

			// Se inserta en las estructuras principales (Sin vectores temporales)
			PERSONAS_lista.agregaFinal(nuevaPersona);
			PERSONAS_hash.insertar(nuevaPersona->getNombreUsuario(), nuevaPersona);
			RANKING_GLOBAL.insertar(nuevaPersona->getExperiencia(), nuevaPersona);
			COMUNIDAD_GRAFO.insertarVertice(nuevaPersona);
		}

		// ==========================================
		// FASE 2: CREACIÓN DEL GRAFO (RED SOCIAL)
		// ==========================================
		uniform_int_distribution<int> distribucionAmigos(2, 5); // Entre 2 y 5 amigos
		uniform_int_distribution<int> idAleatorio(1, TOTAL_USUARIOS); // Para buscar IDs

		// Recorremos la Lista Doble Enlazada que ya existe en memoria (cero memoria extra)
		for (auto personaActual : PERSONAS_lista) {

			int cantidadAmigos = distribucionAmigos(generador);

			for (int j = 0; j < cantidadAmigos; j++) {

				// 1. Generamos un posible nombre de amigo al azar (Ej: "MARIA_3452")
				string nombreAmigoRandom = usuariosBase[distribucionNombres(generador)] + "_" + to_string(idAleatorio(generador));

				// 2. Lo buscamos en la HashTable (¡Búsqueda inmediata O(1)!)
				Persona* amigoEncontrado = PERSONAS_hash.buscar(nombreAmigoRandom);

				// 3. Si el usuario existe en el Hash y no es él mismo, los conectamos en el Grafo
				if (amigoEncontrado != nullptr && amigoEncontrado != personaActual) {
					COMUNIDAD_GRAFO.insertarArista(personaActual, amigoEncontrado);
				}
			}
		}
	}

	void generarCatalogoTienda() {
		// Formato: Nombre, Precio, Popularidad, ValorBeneficio, NivelReq, Rareza, Tipo(1=Ener, 2=Exp)

		// === ECONOMÍA DE ENERGÍA ===
		// Costo base estimado: 1.5 Kiwis por cada 1 punto de Energía.
		CATALOGO_TIENDA.push_back(new ItemTienda("Recarga de 10 Energia", 15, 9500, 10, 1, 1, 1));
		CATALOGO_TIENDA.push_back(new ItemTienda("Bono Pequeno de 25 Energia", 35, 9900, 25, 1, 1, 1));
		CATALOGO_TIENDA.push_back(new ItemTienda("Recarga de 30 Energia", 40, 8200, 30, 2, 2, 1));
		CATALOGO_TIENDA.push_back(new ItemTienda("Recarga de 50 Energia", 65, 6000, 50, 5, 2, 1));
		CATALOGO_TIENDA.push_back(new ItemTienda("Recarga Grande de 100 Energia", 120, 4500, 100, 10, 3, 1));
		CATALOGO_TIENDA.push_back(new ItemTienda("Energia Maxima (500 pts)", 500, 2000, 500, 20, 4, 1));

		// === ECONOMÍA DE EXPERIENCIA ===
		// La experiencia debe ser más cara porque define el ranking.
		CATALOGO_TIENDA.push_back(new ItemTienda("Paquete de 50 Experiencia", 40, 8800, 50, 1, 1, 2));
		CATALOGO_TIENDA.push_back(new ItemTienda("Paquete de 150 Experiencia", 100, 7500, 150, 3, 2, 2));
		CATALOGO_TIENDA.push_back(new ItemTienda("Paquete de 300 Experiencia", 180, 5000, 300, 8, 3, 2));
		CATALOGO_TIENDA.push_back(new ItemTienda("Bono Grande de 800 Experiencia", 400, 3000, 800, 15, 3, 2));
		CATALOGO_TIENDA.push_back(new ItemTienda("Subida Epica de 1500 Experiencia", 700, 1500, 1500, 25, 4, 2));
		CATALOGO_TIENDA.push_back(new ItemTienda("Nivel Magistral (3000 Experiencia)", 1200, 500, 3000, 30, 4, 2));
		for (ItemTienda* item : CATALOGO_TIENDA) {
			ARBOL_TIENDA_OFERTAS.insertar(item->getPrecio(), item);
		}
	}
	void abrirCatalogoInteractivo() {
		int ancho = InterfazConsola::getConsoleWidth();
		int alto = InterfazConsola::getConsoleHeight();

		vector<ItemTienda*> itemsParaMostrar = CATALOGO_TIENDA;

		while (true) {
			Console::Clear();
			InterfazConsola::escribirCentrado("==== TIENDA KIWI (MERCADO GLOBAL) ====", ancho, alto, 0.10f, 0, InterfazConsola::colorAmarillo + InterfazConsola::tNegrita);
			InterfazConsola::escribirCentrado("Tus Monedas Kiwi: " + to_string(PERSONA_actual->getMonedaKiwi()), ancho, alto, 0.15f, 0, InterfazConsola::colorVerde + InterfazConsola::tNegrita);
			InterfazConsola::escribirCentrado("Selecciona un metodo de ordenamiento para explorar los items", ancho, alto, 0.20f, 0, InterfazConsola::colorPlomo);

			InterfazConsola::escribirCentrado("[1] Ordenar Alfabeticamente    ", ancho, alto, 0.28f, 0, InterfazConsola::colorVerdeAgua);
			InterfazConsola::escribirCentrado("[2] Mas Populares Primero      ", ancho, alto, 0.33f, 0, InterfazConsola::colorVerdeAgua);
			InterfazConsola::escribirCentrado("[3] Por Precio (Mas baratos)   ", ancho, alto, 0.38f, 0, InterfazConsola::colorVerdeAgua);
			InterfazConsola::escribirCentrado("[4] Poder del Beneficio        ", ancho, alto, 0.43f, 0, InterfazConsola::colorVerdeAgua);
			InterfazConsola::escribirCentrado("[5] Por Nivel Requerido        ", ancho, alto, 0.48f, 0, InterfazConsola::colorVerdeAgua);
			InterfazConsola::escribirCentrado("[6] Por Rareza (No comparativo)", ancho, alto, 0.53f, 0, InterfazConsola::colorVerdeAgua);

			InterfazConsola::escribirCentrado("[7] COMPRAR UN ITEM (Escribe el nombre)", ancho, alto, 0.60f, 0, InterfazConsola::colorRosa + InterfazConsola::tNegrita);
			// ---> NUEVA OPCIÓN
			InterfazConsola::escribirCentrado("[8] VER VITRINA DE OFERTAS (Usa Arbol AVL)", ancho, alto, 0.65f, 0, InterfazConsola::colorAmarillo + InterfazConsola::tNegrita);

			InterfazConsola::escribirCentrado("[0] Volver al Menu Principal", ancho, alto, 0.70f, 0, InterfazConsola::colorRojo);

			InterfazConsola::gotoxy(ancho / 2 - 2, alto * 0.74f);
			char opcion = _getch();

			if (opcion == '0') break;

			// ==========================================
			// LÓGICA DE COMPRA (OPCIÓN 7)
			// ==========================================
			if (opcion == '7') {
				Console::Clear();
				InterfazConsola::escribirCentrado("=== CAJA REGISTRADORA ===", ancho, alto, 0.20f, 0, InterfazConsola::colorAmarillo);
				InterfazConsola::escribirCentrado("Tus Monedas Kiwi: " + to_string(PERSONA_actual->getMonedaKiwi()), ancho, alto, 0.25f, 0, InterfazConsola::colorVerde);
				InterfazConsola::escribirCentrado("Escribe el nombre exacto del item que deseas comprar:", ancho, alto, 0.35f, 0, InterfazConsola::colorPlomo);

				InterfazConsola::gotoxy(ancho / 2 - 15, alto * 0.40f);
				string nombreCompra;
				cin >> ws;
				getline(cin, nombreCompra);

				ItemTienda* itemEncontrado = nullptr;
				for (ItemTienda* item : CATALOGO_TIENDA) {
					if (item->getNombre() == nombreCompra) {
						itemEncontrado = item;
						break;
					}
				}

				if (itemEncontrado != nullptr) {
					// El nivel lo calculamos asumiendo que cada 10 XP es 1 nivel
					int nivelUsuario = PERSONA_actual->getExperiencia() / 10;

					if (nivelUsuario < itemEncontrado->getNivel()) {
						InterfazConsola::escribirCentrado("Nivel insuficiente. Necesitas ser nivel " + to_string(itemEncontrado->getNivel()), ancho, alto, 0.55f, 0, InterfazConsola::colorRojo);
					}
					else if (PERSONA_actual->getMonedaKiwi() < itemEncontrado->getPrecio()) {
						InterfazConsola::escribirCentrado("No tienes suficientes Monedas Kiwi.", ancho, alto, 0.55f, 0, InterfazConsola::colorRojo);
					}
					else {
						// COMPRA EXITOSA - Restamos las monedas usando valor negativo
						PERSONA_actual->setAgregarMonedaKiwi(-itemEncontrado->getPrecio());
						InterfazConsola::escribirCentrado("¡Compra exitosa! Has adquirido: " + itemEncontrado->getNombre(), ancho, alto, 0.55f, 0, InterfazConsola::colorVerde + InterfazConsola::tNegrita);

						int tipo = itemEncontrado->getTipoBeneficio();
						int valor = itemEncontrado->getValorBeneficio();

						if (tipo == 1) {
							// Otorga Energía. (Usamos gastarEnergia con valor negativo para sumar, o si tienes un set de suma úsalo aquí)
							PERSONA_actual->gastarEnergia(-valor);
							InterfazConsola::escribirCentrado("Beneficio: Has recuperado " + to_string(valor) + " puntos de Energia.", ancho, alto, 0.60f, 0, InterfazConsola::colorCian);
						}
						else if (tipo == 2) {
							// Otorga Experiencia
							PERSONA_actual->setAgregarExperienciaIngles(valor);
							PERSONA_actual->setAgregarExperienciaAleman(valor);
							InterfazConsola::escribirCentrado("Beneficio: Has ganado " + to_string(valor) + " puntos de Experiencia extra.", ancho, alto, 0.60f, 0, InterfazConsola::colorCian);
						}
					}
				}
				else {
					InterfazConsola::escribirCentrado("Item no encontrado. Asegurate de respetar mayusculas y espacios.", ancho, alto, 0.55f, 0, InterfazConsola::colorRojo);
				}

				InterfazConsola::escribirCentrado("Presiona cualquier tecla para continuar...", ancho, alto, 0.75f, 0, InterfazConsola::colorPlomo);
				_getch();
				continue;
			}
			if (opcion == '8') {
				Console::Clear();
				InterfazConsola::escribirCentrado("=== OFERTAS AVL (De Mayor a Menor Precio) ===", ancho, alto, 0.10f, 0, InterfazConsola::colorAmarillo);

				int lineaY = 0;
				// Utilizamos el método procesarRanking del AVL que recorre In-Order inverso
				ARBOL_TIENDA_OFERTAS.procesarRanking([&](ItemTienda* item) {
					string texto = ">> " + item->getNombre() + " | PRECIO: " + to_string(item->getPrecio()) + " KIWIS";
					InterfazConsola::escribirEnPantalla(texto, ancho, alto, 0.25f, 0.20f, lineaY++, InterfazConsola::colorVerdeAgua);
					});

				InterfazConsola::escribirCentrado("Presiona cualquier tecla para volver...", ancho, alto, 0.85f, 0, InterfazConsola::colorPlomo);
				_getch();
				continue;
			}
			// ==========================================
			// LÓGICA DE ORDENAMIENTOS (1 al 6)
			// ==========================================
			string tituloVista = "";
			if (opcion == '1') {
				// Le decimos explícitamente a C++ que T es <ItemTienda*> y casteamos a (int)
				OrdenadorAvanzado::mergeSort<ItemTienda*>(itemsParaMostrar, 0, (int)itemsParaMostrar.size() - 1, [](ItemTienda* a, ItemTienda* b) { return a->getNombre() < b->getNombre(); });
				tituloVista = "ORDEN: ALFABETICO ";
			}
			else if (opcion == '2') {
				OrdenadorAvanzado::quickSort<ItemTienda*>(itemsParaMostrar, 0, (int)itemsParaMostrar.size() - 1, [](ItemTienda* a, ItemTienda* b) { return a->getPopularidad() > b->getPopularidad(); });
				tituloVista = "ORDEN: MAS POPULARES ";
			}
			else if (opcion == '3') {
				OrdenadorAvanzado::shellSort<ItemTienda*>(itemsParaMostrar, [](ItemTienda* a, ItemTienda* b) { return a->getPrecio() < b->getPrecio(); });
				tituloVista = "ORDEN: POR PRECIO ";
			}
			else if (opcion == '4') {
				OrdenadorAvanzado::heapSort<ItemTienda*>(itemsParaMostrar, [](ItemTienda* a, ItemTienda* b) { return a->getValorBeneficio() > b->getValorBeneficio(); });
				tituloVista = "ORDEN: PODER DEL BENEFICIO ";
			}
			else if (opcion == '5') {
				OrdenadorAvanzado::timSort<ItemTienda*>(itemsParaMostrar, [](ItemTienda* a, ItemTienda* b) { return a->getNivel() < b->getNivel(); });
				tituloVista = "ORDEN: NIVEL REQUERIDO ";
			}
			else if (opcion == '6') {
				OrdenadorAvanzado::countingSort<ItemTienda*>(itemsParaMostrar, [](ItemTienda* a) { return a->getRareza(); });
				tituloVista = "ORDEN: RAREZA ";
			}
			else continue;

			// ==========================================
			// PAGINADOR DE RESULTADOS
			// ==========================================
			int pageSize = 20;
			int totalPaginas = (itemsParaMostrar.size() + pageSize - 1) / pageSize;
			int paginaActual = 1;

			while (true) {
				Console::Clear();
				InterfazConsola::escribirCentrado("=== " + tituloVista + " ===", ancho, alto, 0.05f, 0, InterfazConsola::colorRosa + InterfazConsola::tNegrita);

				int inicio = (paginaActual - 1) * pageSize;
				int fin = min(inicio + pageSize, (int)itemsParaMostrar.size());
				int lineaY = 0;

				for (int i = inicio; i < fin; i++) {
					ItemTienda* item = itemsParaMostrar[i];
					string texto = "- " + item->getNombre() + " | Precio: " + to_string(item->getPrecio()) +
						" | Beneficio: +" + to_string(item->getValorBeneficio()) + " " + item->getNombreBeneficio() +
						" | NvlReq: " + to_string(item->getNivel()) + " | " + item->getRarezaString();
					InterfazConsola::escribirEnPantalla(texto, ancho, alto, 0.15f, 0.15f, lineaY++, InterfazConsola::colorCian);
				}

				InterfazConsola::escribirCentrado("< Pagina " + to_string(paginaActual) + " de " + to_string(totalPaginas) + " >", ancho, alto, 0.85f, 0, InterfazConsola::colorAmarillo);
				InterfazConsola::escribirCentrado("Usa <- IZQ y DER -> para navegar | ESC para volver a los ordenamientos", ancho, alto, 0.90f, 0, InterfazConsola::colorPlomo);

				int tecla = _getch();
				if (tecla == 224 || tecla == 0) {
					tecla = _getch();
					if (tecla == DERECHA && paginaActual < totalPaginas) paginaActual++;
					else if (tecla == IZQUIERDA && paginaActual > 1) paginaActual--;
				}
				else if (tecla == ESC) break;
			}
		}
	}
	void menu(string ventana) {
		system("cls"); // Limpia la consola

		// Obtenemos el tamaño de la pantalla una sola vez
		int ancho = InterfazConsola::getConsoleWidth();
		int alto = InterfazConsola::getConsoleHeight();
		float propX = 0.35f; // Mueve el bloque horizontalmente (35% de la pantalla)
		float propY = 0.35f; // Mueve el bloque verticalmente (35% de la pantalla)
		
		int profundidad = historial_ventanas.contarElementos();
		if (profundidad > 0) {
			InterfazConsola::escribirEnPantalla("Profundidad de navegacion: Nivel " + to_string(profundidad), ancho, alto, propX, propY, -2, InterfazConsola::colorVerdeAgua);
		}
		InterfazConsola::escribirEnPantalla("- - - - - - - - MENU DE OPCIONES - - - - - - - -", ancho, alto, propX, propY, 0, InterfazConsola::colorAmarillo);

		if (ventana == "v_main") {
			InterfazConsola::escribirEnPantalla("Bienvenido(a), selecciona una opcion con el teclado para comenzar:", ancho, alto, propX - 0.05f, propY, 2);
			InterfazConsola::escribirEnPantalla("[1] Aprender un idioma", ancho, alto, propX, propY, 4);
			InterfazConsola::escribirEnPantalla("[0] Salir", ancho, alto, propX, propY, 5);
		}
		else if (ventana == "v_idioma") {
			InterfazConsola::escribirEnPantalla("Selecciona el idioma a aprender:", ancho, alto, propX, propY, 2);
			InterfazConsola::escribirEnPantalla("[1] Ingles", ancho, alto, propX, propY, 4);
			InterfazConsola::escribirEnPantalla("[2] Aleman", ancho, alto, propX, propY, 5);
			InterfazConsola::escribirEnPantalla("Presiona ESPACIO para regresar.", ancho, alto, propX, propY, 7, InterfazConsola::colorPlomo);
		}
		else if (ventana == "v_unidad") {
			InterfazConsola::escribirEnPantalla("Selecciona la unidad a aprender:", ancho, alto, propX, propY, 2);
			InterfazConsola::escribirEnPantalla("[1] Unidad 1", ancho, alto, propX, propY, 4);
			InterfazConsola::escribirEnPantalla("[2] Unidad 2", ancho, alto, propX, propY, 5);
			InterfazConsola::escribirEnPantalla("Presiona ESPACIO para regresar.", ancho, alto, propX, propY, 7, InterfazConsola::colorPlomo);
		}
		else if (ventana == "v_leccion") {
			InterfazConsola::escribirEnPantalla("Selecciona la leccion a aprender:", ancho, alto, propX, propY, 2);
			InterfazConsola::escribirEnPantalla("[1] Leccion 1", ancho, alto, propX, propY, 4);
			InterfazConsola::escribirEnPantalla("[2] Leccion 2", ancho, alto, propX, propY, 5);
			InterfazConsola::escribirEnPantalla("Presiona ESPACIO para regresar.", ancho, alto, propX, propY, 7, InterfazConsola::colorPlomo);
		}
	}

	void APRENDER_IDIOMA() {
		string ventana_actual = "v_main";
		string idioma_actual = " ";
		int unidad_actual = 0;
		int ancho = InterfazConsola::getConsoleWidth();
		int alto = InterfazConsola::getConsoleHeight();
		float propX = 0.35f;
		float propY = 0.35f;

		char op;

		do {
			menu(ventana_actual);
			op = _getch();

			// ==================== LÓGICA DE NAVEGACIÓN Y VALIDACIONES ====================
			if (ventana_actual == "v_main") {
				if (op == '1') {
					historial_ventanas.Agregar_a_cima(ventana_actual);
					ventana_actual = "v_idioma";
				}
			}
			else if (ventana_actual == "v_idioma") {
				if (op == '1') {
					// VALIDACIÓN: ¿Tiene el curso de Inglés activo?
					if (PERSONA_actual->getInglesActivo_o_no()) {
						historial_ventanas.Agregar_a_cima(ventana_actual);
						ventana_actual = "v_unidad";
						idioma_actual = "Ingles";
					}
					else {
						InterfazConsola::escribirEnPantalla("[!] No estas inscrito en el curso de Ingles.", ancho, alto, propX, propY, 10, InterfazConsola::colorRojo);
						Sleep(1500);
					}
				}
				else if (op == '2') {
					// VALIDACIÓN: ¿Tiene el curso de Alemán activo?
					if (PERSONA_actual->getAlemanActivo_o_no()) {
						historial_ventanas.Agregar_a_cima(ventana_actual);
						ventana_actual = "v_unidad";
						idioma_actual = "Aleman";
					}
					else {
						InterfazConsola::escribirEnPantalla("[!] No estas inscrito en el curso de Aleman.", ancho, alto, propX, propY, 10, InterfazConsola::colorRojo);
						Sleep(1500);
					}
				}
			}
			else if (ventana_actual == "v_unidad") {
				int uni_num = (op == '1') ? 1 : ((op == '2') ? 2 : 0);
				if (uni_num != 0) {
					bool acceso_unidad = false;

					// VALIDACIÓN: ¿Tiene la Unidad desbloqueada?
					if (idioma_actual == "Ingles") acceso_unidad = PERSONA_actual->getUnidadInglesActivo_o_no(uni_num);
					else if (idioma_actual == "Aleman") acceso_unidad = PERSONA_actual->getUnidadAlemanActivo_o_no(uni_num);

					if (acceso_unidad) {
						historial_ventanas.Agregar_a_cima(ventana_actual);
						ventana_actual = "v_leccion";
						unidad_actual = uni_num - 1; // Para cálculos de índice (0 o 1)
					}
					else {
						InterfazConsola::escribirEnPantalla("[CANDADO] Unidad bloqueada. Completa la anterior primero.", ancho, alto, propX, propY, 10, InterfazConsola::colorAmarillo);
						Sleep(1500);
					}
				}
			}
			else if (ventana_actual == "v_leccion") {
				int lec_num = (op == '1') ? 1 : ((op == '2') ? 2 : 0);
				if (lec_num != 0) {
					bool acceso_leccion = false;

					// VALIDACIÓN: ¿Tiene la Lección desbloqueada?
					if (idioma_actual == "Ingles") acceso_leccion = PERSONA_actual->getLeccionInglesActivo_o_no(lec_num);
					else if (idioma_actual == "Aleman") acceso_leccion = PERSONA_actual->getLeccionAlemanActivo_o_no(lec_num);

					if (acceso_leccion) {

						// ==================== SISTEMA DE ENERGÍA ====================
						if (PERSONA_actual->getEnergia() < 8) {
							InterfazConsola::escribirEnPantalla("[!] ENERGIA INSUFICIENTE. La leccion cuesta 8 y tienes " + to_string(PERSONA_actual->getEnergia()) + ".", ancho, alto, propX, propY, 10, InterfazConsola::colorRojo);
							InterfazConsola::escribirEnPantalla("Visita la Tienda en el Menu Principal.", ancho, alto, propX, propY, 11, InterfazConsola::colorPlomo);
							Sleep(2500);
						}
						else {
							// 1. Descontar energía antes de entrar
							PERSONA_actual->gastarEnergia(8);

							// 2. Cargar el archivo correspondiente
							int indice_global = (lec_num - 1) + (unidad_actual * unidades_por_idioma);
							if (idioma_actual == "Ingles") leccion->cargar_leccion(indice_global, nombres_leccion_EN);
							else leccion->cargar_leccion(indice_global, nombres_leccion_AL);

							// 3. Ejecutar y recibir la experiencia
							int exp_ganada = leccion->ejecutar_leccion();

							// 4. Lógica post-lección (Recompensas y Desbloqueos)
							if (exp_ganada >= 0) {
								if (idioma_actual == "Ingles") {
									PERSONA_actual->setAgregarExperienciaIngles(exp_ganada);
								}
								else if (idioma_actual == "Aleman") {
									PERSONA_actual->setAgregarExperienciaAleman(exp_ganada);
								}
								
								PERSONA_actual->setAgregarMonedaKiwi(5); // Recompensa de 5 kiwis

								// PANTALLA DE VICTORIA REDISEÑADA
								Console::Clear();
								InterfazConsola::escribirCentrado("==============================================", ancho, alto, 0.4f, 0, InterfazConsola::colorVerde);
								InterfazConsola::escribirCentrado("¡LECCION SUPERADA!", ancho, alto, 0.4f, 2, InterfazConsola::colorVerde + InterfazConsola::textoNegrita + InterfazConsola::textoParpadeo);
								InterfazConsola::escribirCentrado("+ " + to_string(exp_ganada) + " EXP agregada a tu perfil.", ancho, alto, 0.4f, 4, InterfazConsola::colorVerdeAgua);
								InterfazConsola::escribirCentrado("+ 5 KIWIS obtenidos.", ancho, alto, 0.4f, 5, InterfazConsola::colorAmarillo);
								InterfazConsola::escribirCentrado("==============================================", ancho, alto, 0.4f, 7, InterfazConsola::colorVerde);

								// LÓGICA DE PROGRESO (Desbloquear la siguiente y Medallas)
								if (idioma_actual == "Ingles") {
									if (unidad_actual == 0 && lec_num == 1) {
										PERSONA_actual->setActivarLeccionInglesPorNumero(2); // Desbloquea U1-L2
									}
									else if (unidad_actual == 0 && lec_num == 2) {
										PERSONA_actual->setActivarUnidadInglesPorNumero(2);  // Desbloquea U2 (Enciende Medalla 1)
										PERSONA_actual->setDesactivarLeccionInglesPorNumero(2); // Bloquea la L2 para la nueva unidad
									}
									else if (unidad_actual == 1 && lec_num == 1) {
										PERSONA_actual->setActivarLeccionInglesPorNumero(2); // Desbloquea U2-L2
									}
									else if (unidad_actual == 1 && lec_num == 2) {
										PERSONA_actual->setCompletarCursoIngles(); // Completa el curso (Enciende Medalla 2)
									}
								}
								else if (idioma_actual == "Aleman") {
									if (unidad_actual == 0 && lec_num == 1) {
										PERSONA_actual->setActivarLeccionAlemanPorNumero(2);
									}
									else if (unidad_actual == 0 && lec_num == 2) {
										PERSONA_actual->setActivarUnidadAlemanPorNumero(2);
										PERSONA_actual->setDesactivarLeccionAlemanPorNumero(2);
									}
									else if (unidad_actual == 1 && lec_num == 1) {
										PERSONA_actual->setActivarLeccionAlemanPorNumero(2);
									}
									else if (unidad_actual == 1 && lec_num == 2) {
										PERSONA_actual->setCompletarCursoAleman();
									}
								}

								// Acomodamos el cursor al centro para que el "Presione una tecla" de system("pause") se vea ordenado
								InterfazConsola::gotoxy(ancho / 2 - 15, alto * 0.4f + 9);
								system("pause");
							}
						}
					}
					else {
						InterfazConsola::escribirEnPantalla("[CANDADO] No tienes acceso a esta leccion aun.", ancho, alto, propX, propY, 10, InterfazConsola::colorAmarillo);
						Sleep(1500);
					}
				}
			}

			// LÓGICA PARA REGRESAR CON SPACEBAR 
			if (op == ' ' && ventana_actual != "v_main") {
				if (!historial_ventanas.isEmpty()) {
					ventana_actual = historial_ventanas.get_Cima_dato();
					historial_ventanas.Eliminar_cima();
				}
			}

		} while (op != '0' || ventana_actual != "v_main");
	}

	

	

public:
	KiwilingoApp() {
		cursoIngles = new Curso("Ingles", 2);
		cursoAleman = new Curso("Aleman", 2);
		leccion = new Leccion();
		PERSONA_actual = nullptr;
		generarCatalogoTienda();
	}
	~KiwilingoApp() {
		delete cursoIngles;
		delete cursoAleman;
		delete leccion;
	}

	static void DibujarLogoInicial() {
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                                                                                                                                               " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                                                                                                                                               " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                                                                                                                                               " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                                                                                                                                               " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                                                                                                                   %                           " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                                                                                 :-:.                        ==    .     @@:                   " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                                                                    .+*########*******########**-        =*             @@@   @@               " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                                                               +**##**-                        +*###*+     .    .-=-    @@   @@*               " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                                                           **#**+         -+++++++++++++++=         =*****    ==:@@.=.   @   @@                " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                                                        ****.      =++++++==------------===++++++=    ..=-=+* =-@@@-==           -@-           " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                                                     ****     -++++==---------------------------==+-%=  +#* *  ==.:==                          " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                                                  :***     ++++=-----------::..........:----------=:#%   .@   .= ..     @#                     " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                                                +**+    +++=--====-----::. *@@@@@@@@@@@%...:-----===:.####-=*               @=@@@@@@           " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                                              ***-   -*+==----=  =---::.@@@   -::--:::-- @@..::---  =------==+*-     @#     @%#####@           " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                                            +**+   =+==-------====-::.@@  --======---===-- %@:::-====-----:--==.-*  @-      @@@@@@@@           " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                                 ++        *++   ++==-------------:.+@  -=====..-====-===:==.@@.:---=.*---*#:=+..++*.                          " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                                         *+*   =+==----=++==-----::@@ -====:.=====--===-.=     @::----:**-- ==+.:=-==+   -@@@     -            " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                                        *++   +==------=  ==-----::@ ==-==.-=     .=-...=  +@@  @.:-------==..+=--:=--:##    :   -==           " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                                      =+*   ++=--------=   =----- @.:==-=.-=   @@   ==-:=. @@@  @  .     ..:- ---#-= # --   ***                " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                           +         +++   +==---------=+=+=----:.@ ==--=.=.    @@@ .=: .- @@@@@@@@@@@@@@@@@@@=--..:.--:.=#  =+*               " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                                    +++   +=--------------------:%@ =---=.-=  @@@@@  =.@@@                      @@@:.::-=-==   +*              " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                                   +++   +=---=++=--------------:@@ =-=-==.=   @@@-  .@   :=@@@@#*-@@@@@@@@@@@@@@@@-@@@.::=+=   +*       +=:   " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                                  +++   +=---=+..++=----------::.@@ -----=.==       =@@@#..  -@@@@ :....  ...-@@:. .  @@@:-=+=  .++      -=    " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                                 =++   +=-----.:-. =----------:@@.@*----===:.-=====:--:@@@@@@=-:%%.---:. @@=.- --- @@=. .:--==+  -++           " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                                 ++   +=-----+ . .+=-------::. @....@@@--:--==========--:-:--:--@@:::..@@=  ##@+#% : .@@ :----+.  +++          " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                                ++   +=------=++++=------::.@@@@+@+....%@@@------:::::::::--=@@@..@  @=@--  ##--#  #  #+@ :---=+   ++          " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                               =+*  ==---------------::.:-@@..@....##-......@@@@@@@@@@@@@@@#.....@@ @@   -@@@@--@@@@@-   @.:---=+   ++         " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                               ++   +=--------==-::..--@@-..=:@@@+...:--==+.................-=:#.:@ @.####@ @@.-@@=-@@@@@@@.----+   ++.        " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                              =+*  ==--------=:..-@@@@-...#=+@  -@@@+#-..::::-==+=+======:::::...%@:@ . ..@:@@  ##@-####. @ ----=+   ++        " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                              ++   +=---------: @@.  ..-:#+@@ ------@@@@##*=....:::::::....-=*-@@@  @@@@##@-@@  ##@-...@@.@.-----+   ++        " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                              ++   +-----------@:@-. @-:*-#@ -@.=----:--@@@@@@%#########@@@@@@.@-#@%@ - -==---------+%=  @-:-----=+  +++       " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                             ==+  ==----------.@@-@.  ##.@@ -@ -==--=------:---+#%@%@%#-@.=-+..#@:@:@@ =@@  ##@-#.####@.+@ :------+   ++       " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                             ++=  +=----------:.@@@@# @@-@. @ -======-==---------------:@.::::: @:@:-#@.@@  =#@-######@@@.:-------+   ++       " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                             ++   +------------:.@@@%--. @#@ -=-======--:@%---===----=--@-:+@@@.@:@:---@@--@@@*:*-=+-@@ ::--------=-  ++       " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                             ++   +-------------:...:::.:@ :-==-=-----:-@@:-==---=-==--:@%%#    @-@:=+---*@@@@..@@@@ .::--===-----==  ++-      " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                             ++   +------=++=-------:: @@ ===--=-------@@:-=----=-------@   .:-.@@@:+++=--:::-*@...::---=++ +==---=+  ++=      " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                             ++   +------=  =-------:#@ ------------:@@*--------=--===-:@@@@@@@@+@=:::::---*@@*.:-------=     =---=+  +==      " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                             ++   +------=++=-------:@#----------:@@@:=--=-----==---==-%@:@-#@-@-@@@@@@@@@@  .::--------=++ +==---=+  ++:      " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                             ++   +-----------------: @@@@@@@@@@@@::-------------------------:--@ ... .....:-----===------===-----+:  ++       " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                             +=+  +=-----------------::. . @=:::--+=--------=-==------------%=#@ :--------------=+==+=------------+   ++       " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                             ==+  ==------------=====-----:.@@---=+*@@#----------=-------%%--@@.:---------------=    =-----------=+  :++       " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                              ++   +------------=   =------:. @@-----=%@@@@---------@@@#---@@..:---======-------=+-=+=-----------=+  +++       " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                              ++:  +=-----------==++=--------:: @@@@@-*+++##==+%@@@*-:::@@@ .::---=--..:---------====------------+   ++        " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                              .+#  :+--------------------=+==--::. %@--+++=--@:----:@@@@@ ::------=.#. %+-=---------------------=+  =+*        " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                               *+   +=--------------------  #:----:.#@-:::-@@@@@@@@:::-@::--------=.@  .#-=---------------------+   ++         " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                         .      ++   +----------=========*@@#=+++++--.@@@@@+------@@@@#---=++++++++-*@@%-=++++=======----------=+  =+*         " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                                @=+  +=---------.   .:::: @: :.    .: -@ @.   .:. -@.@    .:.      :..# --:::::::    ---------=+   ++          " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                                 ++   -----***#+==#.      @@   . .:    @.@@@@-    .@.@@@@        .   @@.          #+*%####*=---   *++          " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                                 -+* =#++-=*   #++%%@%@=.            @@.......@@ @@.......@@                 -%@###@.    .-#*=*@ -=+           " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                                  =#+=---+@   **@:  :-++****#@@+@@@@@##@@@@@@@%%%%@@@@@@@@##@@@@@@@@@-=@**#%%#*==%.        .*--+*#@            " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                                   ==-=-=+          +@   %@#=-::::::::::::::::::::::::::::::::::::::::-=+##.  -*=:   @##%*  .%=--*             " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                                   =+--+@       =@%*%   -:  -+++@#+--=+*+-::==-==---=------=++=--=*%*+=#.     .++-.  #--=%  .-=--*             " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                                   *+-=#   -@   +--*-   @:  -#%   -*+@  %+@@==+**+---=*%@**% -#+-#   ##.  -@@@@@%%.  *##*%  .*=--*             " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                                   -*=*-   =*   @=-=   %%-  =@    -+*   #   -#   *=--+-   @.   #+%.  *%   @+     -@.        .*=-+@             " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                                    %=-=*#*+*:   #@   -==-  #     =@   -@   +*   #-=-=+   @      @-  .@   %*- -  .@%-..... #++--=-      :      " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                                    -==---==+#  .+    %=#-     @  -   -#%   @=   #----%   @%   .     .@-   =@@@   :=*##%##*+---=@              " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                                     ##+===--=##+-*  %+-+-    @*     %#*=   @-   #--=:@   #@   @.    .-##.      .-**+*+*=-====+#               " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                                      .@+---=*  %*%%@#==+=   #+#    -+=*-   %-   @###+@   @*  .%+%.   .*+#%%-=@%%##- =  +=-=+*@                " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                                        =++-* - @ @ - %**#*#+=-%-  -#=--   -*-        @   ++  ..++*#..++-=++#**-== % *:  ==+@                  " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                                          *%*###--@-      -%%%##*##*=--+@ -@*@........*-..@=#@@%*--=***-++*.- @@   -@#**##%                    " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                                             -%*+=-=# = +#   -  *--*=+#*#%#+==***+*+*+=+#*+++=+ ###-@- +*    .  -=*=++#%.                      " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                                                .@**#***+=@ - @ -  *% %  ---* %=@#@@%@#@ =--  % -- @@ : #+-@##*++*##@                          " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                                                    -*##*++=*=*=#  #* - %  @ @ @   -  :   *@  *      =#%+==+*##%@                              " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                                                         -%%*##+**+==+*++*-#:  @:%:- # - .%#=#+*##*++++**#@-                                   " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                                                               .+@######*#+++*++==+******=-++#**###%@-                                         " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                                                                         :-@%#+*#****++*%@@-.                                                  " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                                                                                                                                               " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                                                                 DERECHOS DE AUTOR 2026-1 UPC                                                  " << InterfazConsola::colorReset;
	}

	void Empezar() {
		Console::CursorVisible = false;
		InterfazConsola::ConfigurarConsola();
		system("cls");
		
		cargarPersonas();
		cargarDiccionario();

		// 1. Aseguramos que todos los usuarios sean vértices en el Grafo
		for (auto p : PERSONAS_lista) { COMUNIDAD_GRAFO.insertarVertice(p); }

		// 2. Cargamos las amistades previas
		cargarComunidad(); // <--- NUEVO

		if (PERSONAS_lista.esVacia()) {
			inyectarUsuariosPrueba();
			guardarPersonas();
			guardarComunidad(); // <--- Guardamos las amistades aleatorias recién creadas
		}
		int ancho = InterfazConsola::getConsoleWidth();
		int alto = InterfazConsola::getConsoleHeight();
		
		vector<string> agradecimiento = {
" ..|\'\'\'.|                           ||                                                                                   \'||\'  |\'   ||               ||  \'||\'       ||                           .|. ",
".|\'     \'  ... ..   ....     ....  ...   ....    ....     ... ...    ...   ... ..     ... ...   ....   ....   ... ..      || .\'    ...  ... ... ... ...   ||       ...  .. ...     ... .   ...   ||| ",
"||    ....  ||\' \'\' \'\' .||  .|   \'\'  ||  \'\' .||  ||. \'      ||\'  || .|  \'|.  ||\' \'\'     ||  ||  ||. \'  \'\' .||   ||\' \'\'     ||\'|.     ||   ||  ||  |   ||   ||        ||   ||  ||   || ||  .|  \'|. \'|\' ",
"\'|.    ||   ||     .|\' ||  ||       ||  .|\' ||  . \'|..     ||    | ||   ||  ||         ||  ||  . \'|.. .|\' ||   ||         ||  ||    ||    ||| |||    ||   ||        ||   ||  ||    |\'\'   ||   ||  |  ",
" \'\'|...\'|  .||.    \'|..\'|\'  \'|...\' .||. \'|..\'|\' |\'..|\'     ||...\'   \'|..|\' .||.        \'|..\'|. |\'..|\' \'|..\'|\' .||.       .||.  ||. .||.    |   |    .||. .||.....| .||. .||. ||.  \'||||.  \'|..|\'  .  ",
"                                                           ||                                                                                                                    .|....\'         \'|\' ",
"                                                          \'\'\'\'                                                                                                                                       "
		};
		auto Creditos = [&]() {
			float posicionY = 0.4f;
			InterfazConsola::dibujarArteASCII(agradecimiento, InterfazConsola::colorAmarillo, 0, -0.3f*alto, ancho, alto);
			InterfazConsola::escribirCentrado("DESARROLLADORES", ancho, alto, posicionY, 0, InterfazConsola::colorCian);
			InterfazConsola::escribirCentrado("Abril Abigail Cirineo Sanchez", ancho, alto, posicionY, 3, InterfazConsola::colorAmarillo);
			InterfazConsola::escribirCentrado("Elem Neyer Morales Penadillo", ancho, alto, posicionY, 5, InterfazConsola::colorAmarillo);
			InterfazConsola::escribirCentrado("Matheo Fabian Anthony Astudillo Oliva", ancho, alto, posicionY, 7, InterfazConsola::colorAmarillo);


			InterfazConsola::escribirCentrado("Estructura de datos avanzados", ancho, alto, 0.7f, 0, InterfazConsola::colorVerde);

			InterfazConsola::escribirCentrado("2026-1", ancho, alto, 0.8f, 0, InterfazConsola::colorMorado);

			};

		DibujarLogoInicial();
		Sleep(4000);
		Console::Clear();

		int opcion = -1;
		bool acceder_menu_principal = false;
		while (true)
		{
			menuInicial(opcion);
			switch (opcion)
			{
			case 1:
				acceder_menu_principal = iniciar_sesion();
				break;
			case 2:
				acceder_menu_principal = registrarse();
				break;
			case 3:
				Console::Clear();
				Creditos();
				InterfazConsola::escribirCentrado("Presiona cualquier tecla para continuar...", InterfazConsola::getConsoleWidth(), InterfazConsola::getConsoleHeight(), 0.9f, 0, InterfazConsola::colorPlomo);
				system("pause>0");
				exit(0);

			}
			if (acceder_menu_principal)
			{
				menu_Principal();
				acceder_menu_principal = false; // Reiniciamos la variable para que no entre al menú principal sin pasar por el login/registro
				opcion = 1; // Reiniciamos la opción para que siempre seleccione "Iniciar Sesión" al volver al menú inicial
			}

		}
	}

private:
	void menuInicial(int& opcion) {
		Console::Clear();
		int ancho = InterfazConsola::getConsoleWidth();
		int alto = InterfazConsola::getConsoleHeight();
		int indiceSeleccion = 1; // Para saber qué opción está seleccionada (1 = Iniciar Sesión, 2 = Registrarse, 3 = Salir)
		vector <string> INICIAR_SESION = {
			"  ___       _      _              ____            _             ",
			" |_ _|_ __ (_) ___(_) __ _ _ __  / ___|  ___  ___(_) ___  _ __  ",
			"  | || \'_ \\| |/ __| |/ _` | \'__| \\___ \\ / _ \\/ __| |/ _ \\| \'_ \\ ",
			"  | || | | | | (__| | (_| | |     ___) |  __/\\__ \\ | (_) | | | |",
			" |___|_| |_|_|\\___|_|\\__,_|_|    |____/ \\___||___/_|\\___/|_| |_|"
		};
		vector <string> REGISTRARSE = {
			"  ____            _     _                           ",
			" |  _ \\ ___  __ _(_)___| |_ _ __ __ _ _ __ ___  ___ ",
			" | |_) / _ \\/ _` | / __| __| \\'__/ _` | \\'__/ __|/ _ \\",
			" |  _ <  __/ (_| | \\__ \\ |_| | | (_| | |  \\__ \\  __/",
			" |_| \\_\\___|\\__, |_|___/\\__|_|  \\__,_|_|  |___/\\___|",
			"            |___/                                   "
		};
		vector <string> SALIR = {
			"  ____        _ _      ",
			" / ___|  __ _| (_)_ __ ",
			" \\___ \\ / _` | | | \\\'__|",
			"  ___) | (_| | | | |   ",
			" |____/ \\__,_|_|_|_|   "
		};

		auto dibujarMenu = [&]() {
			InterfazConsola::dibujarArteASCII(INICIAR_SESION, [&]() {return (indiceSeleccion == 1) ? InterfazConsola::colorVerde + InterfazConsola::textoParpadeo : ""; }(), 0, -10, ancho, alto);
			InterfazConsola::dibujarArteASCII(REGISTRARSE, [&]() {return (indiceSeleccion == 2) ? InterfazConsola::colorVerde + InterfazConsola::textoParpadeo : ""; }(), 0, 0, ancho, alto);
			InterfazConsola::dibujarArteASCII(SALIR, [&]() {return (indiceSeleccion == 3) ? InterfazConsola::colorVerde + InterfazConsola::textoParpadeo : ""; }(), 0, 10, ancho, alto);
			};

		vector<string> qrInstruccion = {

			".....................................................................................................",
			".....................................................................................................",
			".....................................................................................................",
			"....  ..........................     ................  ....  ......  .........................  .....",
			"....  =@@@@@@@@@@@@@@@@@@@@@@@@.     :#@@@@@@@@@@@@*:  %@@@. :*@@*.  %@@@@@@@@@@@@@@@@@@@@@@@+  .....",
			"....  =@@@@@@@@@@@@@@@@@@@@@@@@.     :*@@@@@@@@@@@@*:..%@@@..:*@@+.  %@@@@@@@@@@@@@@@@@@@@@@@+  .....",
			"....  =@@@-                =@@@.         #@@@      =%@@@@@@@@%=      %@@#                :%@@+  .....",
			"....  =@@@-  .::::::::::.  =@@@. ..:::.  #@@@::::::=#%%%%%%%%#=::..  %@@#  .::::::::::.  :%@@+  .....",
			"....  =@@@-  -@@@@@@@@@%-  =@@@. .=@@%-  #@@@@@@@@@*:        :*@@*.  %@@#  :%@@@@@@@@@+  :%@@+  .....",
			"....  =@@@-  -@@@@@@@@@%-  =@@@. .=@@%-  +######%@@*:  ------=#@@*.  %@@#  :%@@@@@@@@@+  :%@@+  .....",
			"....  =@@@-  -@@@@@@@@@%-  =@@@. .=@@%-        .=@@*:  %@@@@@@@@@*.  %@@#  :%@@@@@@@@@+  :%@@+  .....",
			"....  =@@@-  -@@@@@@@@@%-  =@@@. .=@@%-  -======+**=.  %@@@@@@#**=.  %@@#  :%@@@@@@@@@+  :%@@+  .....",
			"....  =@@@-  -@@@@@@@@@%-  =@@@. .=@@%-  #@@@@@@*      %@@@@@%=      %@@#  :%@@@@@@@@@+  :%@@+  .....",
			"....  =@@@-  :+++++++++=:  =@@@. .=@@@*++++++@@@*  :+++++++@@%=      %@@#  .=+++++++++-  :%@@+  .....",
			"....  =@@@-                =@@@. .=@@@@@@-. .@@@*  =%@@:.  @@%=      %@@#                :%@@+  .....",
			"....  =@@@%%%%%%%%%%%%%%%%%%@@@. .=@@%=::#%%%:::=%%*:::#%%%:::*%%+.  %@@@%%%%%%%%%%%%%%%%%@@@+  .....",
			"....  =%@@@@@@@@@@@@@@@@@@@@@@@. .=@@%-..#@@@...=@@*:..%@@@. :*@@*.  #@@@@@@@@@@@@@@@@@@@@@@@+  .....",
			"....                             .=@@@@@@-. .@@@*  =%@@:.    :*@@*.                             .....",
			"....  .....  ................... .=@@@@@@-...@@@*..=%@@-.....:*@@+.  ..................         .....",
			"....  =@@@-  -@@@@@@@@@@@@@@@@@.     :#@@@@@@@@@@@@@@@@@@@@@@%=      %@@@@@@@@@@@@@@@@+         .....",
			"....  -%@@-  -@@@@@@@@@@@@@@@@@. ....:#@@@@@@@@@@@@@@@@@@@@@@%=  ....#@@@@@@@@@@@@@@@@=  .....  .....",
			"....         -@@@-     :#@@*.    .=@@@@@@-. .@@@@@@*:  %@@@@@%=  =@@@:. -@@@@@@+.        :%@@+  .....",
			"....  .....  -@@@-...  :#@@*.... .=@@@@@@-. .@@@@@@*:..#@@@@@%=..+@@@-..=@@@@@@+. .....  :%@@+  .....",
			"....  =@@@-  -@@@@@@*  :#@@@@@@.     :#@@-. .@@@@@@@@@@:.  @@@@@@@@@@@@@#  :%@@+. :%@@+         .....",
			"....  =@@@-  -@@@@@@*  :#@@@@@@. ....:#@@-. .@@@@@@@@@@-...@@@@@@@@@@@@@*  :#@@+. :#@@=         .....",
			"....  =@@@-     .#@@*  :#@@*.    .=@@@@@@-. .@@@*      %@@@. :*@@@@@@:.                         .....",
			"....  -*##:     .#@@#---*##+---  .=@@@%##=---###*--:.  *###---*##%@@@=-------------.  :------:  .....",
			"....            .#@@@@@%-  =@@@. .=@@%-  #@@@  .=@@*:      @@%=  =@@@@@@@@@@@@@@@@%:  +@@@@@@+  .....",
			"....  -%@@@@@@@@%-.......  ..... .=@@@@@@-:..  .=@@*:      ..:*@@+:.....=@@@@@@*:...  ...-%@@+  .....",
			"....  =@@@@@@@@@@-               .=@@@@@@-.    .=@@*:        :*@@*.     -@@@@@@+.        :%@@+  .....",
			"....  =@@@=::=@@@@%%%%%%%%%%%%%. ..::-%@@@%%#  .=@@*:  *%%%. ..::+%%%%%%*::-%@@+. .#%%=  .:::.  .....",
			"....  =@@@-  -@@@@@@@@@@@@@@@@@.     :#@@@@@@  .=@@*:  %@@@.     =@@@@@@#  :%@@+. :%@@+         .....",
			"....  =@@@-  -@@@@@@*::::::::::. .=%%@@@@@@@@  .=@@@@%%-:::.     .::::::.  ..::.. ..::+%%%%%%+  .....",
			"....  =@@@-  -@@@@@@*            .=@@@@@@@@@@  .=@@@@@@:.                             +@@@@@@+  .....",
			"....  =@@@-  ...:#@@*  :#@@@@@@. .=@@@@@@-...  .=@@@@@@:.  @@@@@@@@@@@@@@@@@@@@@@@%:  ...:%@@+  .....",
			"....  =@@@-     .#@@*  :#@@@@@@. .=@@@@@@-.    .=@@@@@@:.  @@@@@@@@@@@@@@@@@@@@@@@%:     :%@@+  .....",
			"....  .....     .....  ......... .=@@%-..#@@@@@@@@@*:....  ..:*@@*.........:%@@*....     :%@@+  .....",
			"....  .........................  .=@@%-  #@@@@@@@@@*:...     :*@@*.  ....  :%@@+.  ......:%@@+  .....",
			"....  =@@@@@@@@@@@@@@@@@@@@@@@@.  .....  ....@@@*..=%@@:.    :*@@*.  %@@#  :%@@+. :%@@@@@@@@@+  .....",
			"....  =@@@#****************%@@@. .:------.. .##*=  -*##==--. :*@@*.  +*#+  :%@@#=-=*########*=  .....",
			"....  =@@@-                =@@@. .=@@@@@@-.            %@@@. :*@@*.        :%@@@@@%:            .....",
			"....  =@@@-  :++++++++++:  =@@@. .=@@@*++:.    .:++-.  %@@@++*%@@%+++++++++*@@@@@@%:            .....",
			"....  =@@@-  -@@@@@@@@@%-  =@@@. .=@@%-        .=@@*:  %@@@@@@@@@@@@@@@@@@@@@@@@@@%:            .....",
			"....  =@@@-  -@@@@@@@@@%-  =@@@. .=@@%-     .***+==-.  -======#@@#=========+%@@#==-.  =******-  .....",
			"....  =@@@-  -@@@@@@@@@%-  =@@@. .=@@%-     .@@@*            :*@@*.        :%@@+.     +@@@@@@+  .....",
			"....  =@@@-  -@@@@@@@@@%-  =@@@. .=@@%-  +###---:  -*######. .:--+######+  :%@@+. .*##+--=@@@+  .....",
			"....  =@@@-  -@@@@@@@@@%-  =@@@. .=@@%-  #@@@      =%@@@@@@.     =@@@@@@#  :%@@+. :%@@+  :%@@+  .....",
			"....  =@@@-  .::::::::::.  =@@@. ..:::.  #@@@%%%%%%*-::::::.     =@@@@@@@%%%@@@@%%#-::+%%#-::.  .....",
			"....  =@@@-                =@@@.         #@@@@@@@@@*:            =@@@@@@@@@@@@@@@@%:  +@@%:     .....",
			"....  =@@@@@@@@@@@@@@@@@@@@@@@@. .=@@#-  #@@@...=@@@@@@@@@@.     .................:#@@@@@@@@@+  .....",
			"....  -%@@@@@@@@@@@@@@@@@@@@@@@. .=@@%-  #@@%  .=@@@@@@@@@@.                      :#@@@@@@@@@+  .....",
			"....                                                                                            .....",
			".....................................................................................................",
			"....................................................................................................."


		};
		

		dibujarMenu();
		while (true)
		{
			InterfazConsola::escribirCentrado("PRESIONE [5] PARA APRENDER A USAR EL PROGRAMA", ancho, alto, 0.9f, 0, InterfazConsola::colorMorado);
			if (_kbhit())
			{
				// 1. Guardamos la tecla presionada
				int tecla = _getch();

				// 2. Verificamos si es una tecla extendida (224 o 0)
				if (tecla == 224 || tecla == 0)
				{
					// Como es extendida, llamamos a _getch() de nuevo 
					// para obtener el código real de la flecha
					tecla = _getch();

					if (tecla == ARRIBA) {

						// Aquí pones tu lógica para subir en el menú
						if (indiceSeleccion <= 1)
						{
							indiceSeleccion = 3; // Si estamos en la opción 1, vamos a la 3
						}
						else
						{
							indiceSeleccion--; // Si estamos en la opción 2 o 3, bajamos uno
						}
					}
					else if (tecla == ABAJO) {

						// Aquí pones tu lógica para bajar en el menú
						if (indiceSeleccion >= 3)
						{
							indiceSeleccion = 1; // Si estamos en la opción 3, vamos a la 1
						}
						else
						{
							indiceSeleccion++; // Si estamos en la opción 1 o 2, subimos uno
						}
					}

					dibujarMenu();



				}
				else
				{
					// 3. Si no fue 224 o 0, es una tecla normal (letras, números, Enter)
					if (tecla == ENTER) {
						opcion = indiceSeleccion; // Guardamos la opción seleccionada
						break; // Rompe el while y sale
					}
					// Si quieres salir con la tecla ESC (código 27)
					else if (tecla == ESC) {
						opcion = 3; // Guardamos la opción seleccionada
						break; // Rompe el while y sale
					}
					else if (tecla == '5')
					{
						Console::Clear();
						//mostrar QR del readme de github
						InterfazConsola::dibujarArteASCII(qrInstruccion, InterfazConsola::textoNegrita, 0, 0, ancho, alto);
						system("pause>0");
						Console::Clear();
						dibujarMenu();
					}
				}
			}

		}

	}

	bool iniciar_sesion() {
		float proporcionY = 0.4f; // Proporción vertical para el primer texto
		float proposicionX = 0.45f;
		// 1. Calculas el tamaño UNA SOLA VEZ al entrar a la pantalla
		int anchoPantalla = InterfazConsola::getConsoleWidth();
		int altoPantalla = InterfazConsola::getConsoleHeight();
		do {
			Console::Clear();
			InterfazConsola::escribirEnPantalla("INGRESE SU NOMBRE DE USUARIO: ", anchoPantalla, altoPantalla, proposicionX, proporcionY, 0);
			string usuario;
			getline(cin >> ws, usuario);

			// 1. Guardamos el puntero al puntero sin desreferenciar aún
			Persona* resultadoBusqueda = PERSONAS_hash.buscar(usuario);

			// 2. Verificamos si encontró algo
			if (resultadoBusqueda != nullptr) {
				Persona* temp = resultadoBusqueda; // Ahora sí es seguro extraer a la Persona

				while (true) {
					InterfazConsola::escribirEnPantalla("INGRESE SU CONTRASENA: ", anchoPantalla, altoPantalla, proposicionX, proporcionY, 1);
					string contrasena;
					getline(cin >> ws, contrasena);
					if (temp->getContrasena() == contrasena) {
						PERSONA_actual = temp; // Asignamos la Persona encontrada a la variable global
						return true; // Éxito
					}
					else {
						InterfazConsola::escribirEnPantalla("Contraseña incorrecta.", anchoPantalla, altoPantalla, proposicionX, proporcionY, 2);
						InterfazConsola::escribirEnPantalla("[1]Inténtalo de nuevo.", anchoPantalla, altoPantalla, proposicionX, proporcionY, 3);
						InterfazConsola::escribirEnPantalla("[0]SALIR.", anchoPantalla, altoPantalla, proposicionX, proporcionY, 4);

						if (_getch() == '0') return false;
						else
						{

							Console::Clear();
							InterfazConsola::escribirEnPantalla("INGRESE SU NOMBRE DE USUARIO: " + usuario, anchoPantalla, altoPantalla, proposicionX, proporcionY, 0);

						}
					}
				}
			}
			else {
				InterfazConsola::escribirEnPantalla("Usuario no encontrado.", anchoPantalla, altoPantalla, proposicionX, proporcionY, 1);
				InterfazConsola::escribirEnPantalla("[1]Inténtalo de nuevo.", anchoPantalla, altoPantalla, proposicionX, proporcionY, 2);
				InterfazConsola::escribirEnPantalla("[0]SALIR.", anchoPantalla, altoPantalla, proposicionX, proporcionY, 3);

				if (_getch() == '0') return false;

			}
		} while (true);
	}


	bool registrarse() {

		float proporcionY = 0.4f; // Proporción vertical para el primer texto
		float proposicionX = 0.4f;
		// 1. Calculas el tamaño UNA SOLA VEZ al entrar a la pantalla
		int anchoPantalla = InterfazConsola::getConsoleWidth();
		int altoPantalla = InterfazConsola::getConsoleHeight();
		string usuario;
		while (true)
		{
			Console::Clear();
			InterfazConsola::escribirEnPantalla("CREE SU NOMBRE DE USUARIO: ", anchoPantalla, altoPantalla, proposicionX, proporcionY, 0);
			getline(cin >> ws, usuario);
			
			if (PERSONAS_hash.buscar(usuario) != nullptr)
			{
				InterfazConsola::escribirEnPantalla("ESTE NOMBRE DE USUARIO YA ESTA EN USO", anchoPantalla, altoPantalla, proposicionX, proporcionY, 2, InterfazConsola::colorRojo);
				InterfazConsola::escribirEnPantalla("", anchoPantalla, altoPantalla, proposicionX, proporcionY, 3);
				system("pause");
			}
			else
			{
				break;
			}
		}


		InterfazConsola::escribirEnPantalla("CREE SU CONTRASENA: ", anchoPantalla, altoPantalla, proposicionX, proporcionY, 1);
		string contrasena;
		getline(cin >> ws, contrasena);
		int opcion;
		do
		{
			InterfazConsola::escribirEnPantalla("ELIJA EL IDIOMA QUE VA A APRENDER ", anchoPantalla, altoPantalla, proposicionX, proporcionY, 2);
			InterfazConsola::escribirEnPantalla("[1] INGLES", anchoPantalla, altoPantalla, proposicionX, proporcionY, 3);
			InterfazConsola::escribirEnPantalla("[2] ALEMAN", anchoPantalla, altoPantalla, proposicionX, proporcionY, 4);
			InterfazConsola::escribirEnPantalla("[3] INGLES Y ALEMAN ", anchoPantalla, altoPantalla, proposicionX, proporcionY, 5);
			InterfazConsola::escribirEnPantalla("Opcion: ", anchoPantalla, altoPantalla, proposicionX, proporcionY, 6);
			cin >> opcion;
		} while (opcion < 1 || opcion >3);

		Persona* nuevaPersona = new Persona(usuario, contrasena);
		if (opcion == 1 || opcion == 3)
		{
			nuevaPersona->setActivarIngles();
			nuevaPersona->setActivarUnidadInglesPorNumero(1);
			nuevaPersona->setActivarLeccionInglesPorNumero(1);
		}
		if (opcion == 2 || opcion == 3)
		{
			nuevaPersona->setActivarAleman();
			nuevaPersona->setActivarUnidadAlemanPorNumero(1);
			nuevaPersona->setActivarLeccionAlemanPorNumero(1);
		}
		
		PERSONAS_lista.agregaFinal(nuevaPersona);
		PERSONAS_hash.insertar(nuevaPersona->getNombreUsuario(), nuevaPersona);
		RANKING_GLOBAL.insertar(nuevaPersona->getExperiencia(), nuevaPersona);
		InterfazConsola::escribirEnPantalla("Registro exitoso!!! ", anchoPantalla, altoPantalla, proposicionX, proporcionY, 7, InterfazConsola::colorVerde);
		InterfazConsola::escribirEnPantalla(usuario + " Por tu registro ganaste 5 monedas kiwis!!", anchoPantalla, altoPantalla, proposicionX, proporcionY, 8);
		InterfazConsola::escribirEnPantalla(" Lo necesitaras luego", anchoPantalla, altoPantalla, proposicionX, proporcionY, 9);
		InterfazConsola::escribirEnPantalla(" ", anchoPantalla, altoPantalla, proposicionX, proporcionY, 10);
		system("pause");
		PERSONA_actual = nuevaPersona; // Iniciamos sesión automáticamente con el nuevo usuario
		return true; // Simulamos que el registro fue exitoso
	}

	void menu_Principal() {
		Console::Clear();
		// 1. Obtenemos las medidas reales de la pantalla actual
		int ancho = InterfazConsola::getConsoleWidth();
		int alto = InterfazConsola::getConsoleHeight();
		int indiceSeleccionado = 1; // Para saber qué opción está seleccionada (1 = Iniciar Sesión, 2 = Registrarse, 3 = Salir)
		int indiceBuscar = 1;
		bool dentroDelTop = false;
		vector <string> APRENDER = {
			"      __   __   ___       __   ___  __  ",
			" /\\  |__) |__) |__  |\\ | |  \\ |__  |__) ",
			"/~~\\ |    |  \\ |___ | \\| |__/ |___ |  \\ "
		};
		vector <string> RANKING = {
			" __                         __  ",
			"|__)  /\\  |\\ | |__/ | |\\ | / _` ",
			"|  \\ /~~\\ | \\| |  \\ | | \\| \\__> "

		};
		vector <string> TIENDA = {
			"___    ___       __       ",
			" |  | |__  |\\ | |  \\  /\\  ",
			" |  | |___ | \\| |__/ /~~\\ "

		};
		vector <string> PERFIL = {
			" __   ___  __   ___        ",
			"|__) |__  |__) |__  | |    ",
			"|    |___ |  \\ |    | |___ "


		};
		vector <string> CERRAR_SESION = {
			" __   ___  __   __        __      __   ___  __     __       ",
			"/  ` |__  |__) |__)  /\\  |__)    /__` |__  /__` | /  \\ |\\ | ",
			"\\__, |___ |  \\ |  \\ /~~\\ |  \\    .__/ |___ .__/ | \\__/ | \\| "

		};
		vector<string> LOGO = {

				"    , ___     __ __ __ __    __ __ __    __ __  __   ___    ___  ",
				"  `\\/{o,o}    || // || ||    || || ||    || ||\\ ||  // \\\\  // \\\\ ",
				"   / /)  )    ||<<  || \\\\ /\\ // || ||    || ||\\\\|| (( ___ ((   ))",
				"  /,--\"-\"-    || \\\\ ||  \\V/\\V/  || ||__| || || \\||  \\\\_||  \\\\_// ",
		};
		vector<string> RANKING_TOP_5 = {
						" _____ ___  ____    ____    ____      _    _   _ _  _____ _   _  ____   _  _______        _____ _   _ ",
						"|_   _/ _ \\|  _ \\  | ___|  |  _ \\    / \\  | \\ | | |/ /_ _| \\ | |/ ___| | |/ /_ _\\ \\      / /_ _| \\ | |",
						"  | || | | | |_) | |___ \\  | |_) |  / _ \\ |  \\| | \' / | ||  \\| | |  _  | \' / | | \\ \\ /\\ / / | ||  \\| |",
						"  | || |_| |  __/   ___) | |  _ <  / ___ \\| |\\  | . \\ | || |\\  | |_| | | . \\ | |  \\ V  V /  | || |\\  |",
						"  |_| \\___/|_|     |____/  |_| \\_\\/_/   \\_\\_| \\_|_|\\_\\___|_| \\_|\\____| |_|\\_\\___|  \\_/\\_/  |___|_| \\_|"
		};

		vector<string> USUARIO;
		string marco;

		string nombreUsuario = " USUARIO: " + PERSONA_actual->getNombreUsuario(); // aqui se define el nobre de usuario
		for (int i = 0; i < nombreUsuario.size() + 4; i++)
		{
			marco += "-";
		}
		USUARIO.push_back(marco);
		USUARIO.push_back("| " + nombreUsuario + " |");
		USUARIO.push_back(marco);



		vector<string> TIENDA_Energia_Item = {
							"=====================================================================",
							"||        |                                                         ||",
							"||      \\ | /     ___ _     ___ __  __ ___ _____  _    ____   ___   ||",
							"||       \\*/     |_ _| |   |_ _|  \\/  |_ _|_   _|/ \\  |  _ \\ / _ \\  ||",
							"||    --**O**--   | || |    | || |\\/| || |  | | / _ \\ | | | | | | | ||",
							"||       /*\\      | || |___ | || |  | || |  | |/ ___ \\| |_| | |_| | ||",
							"||      / | \\    |___|_____|___|_|  |_|___| |_/_/   \\_\\____/ \\___/  ||",
							"||        |	                                                     ||",
							"||                  [8] PARA COMPRAR       {1000 KIWIS}                    ||",
							"====================================================================="

		};

		auto dibujarOrigenX = [&](const vector<string>& arte) {
			return  -((ancho - arte[0].length()) / 2);
			};
		auto dibujarOrigenY = [&](const vector<string>& arte) {
			return  -((alto / 2) - (arte.size() / 2));
			};
		auto devolverVectorConMarco = [](vector<string>& vector, string texto, string marco, string lateralesI, string lateralesD) {
			string marcoArribayAbajo;
			for (int i = 0; i < texto.size() + lateralesI.size(); i++)
			{
				marcoArribayAbajo += marco;
			}
			vector.push_back(marcoArribayAbajo);
			vector.push_back(lateralesI + texto + lateralesD);
			vector.push_back(marcoArribayAbajo);


			};

		while (true)
		{


			//dibujar menu abajo
			InterfazConsola::dibujarArteASCII(APRENDER, [&]() { return (indiceBuscar == 1 && indiceSeleccionado != 1) ? InterfazConsola::colorRosa : (indiceSeleccionado == 1) ? InterfazConsola::colorVerde : ""; }(), -4 * ancho / 10, 9 * alto / 20, ancho, alto);
			InterfazConsola::dibujarArteASCII(RANKING, [&]() { return (indiceBuscar == 2 && indiceSeleccionado != 2) ? InterfazConsola::colorRosa : (indiceSeleccionado == 2) ? InterfazConsola::colorVerde : ""; }(), -2 * ancho / 10, 9 * alto / 20, ancho, alto);
			InterfazConsola::dibujarArteASCII(TIENDA, [&]() { return (indiceBuscar == 3 && indiceSeleccionado != 3) ? InterfazConsola::colorRosa : (indiceSeleccionado == 3) ? InterfazConsola::colorVerde : ""; }(), -ancho / 20, 9 * alto / 20, ancho, alto);
			InterfazConsola::dibujarArteASCII(PERFIL, [&]() { return (indiceBuscar == 4 && indiceSeleccionado != 4) ? InterfazConsola::colorRosa : (indiceSeleccionado == 4) ? InterfazConsola::colorVerde : ""; }(), 2 * ancho / 20, 9 * alto / 20, ancho, alto);
			InterfazConsola::dibujarArteASCII(CERRAR_SESION, [&]() { return (indiceBuscar == 5 && indiceSeleccionado != 5) ? InterfazConsola::colorRosa : (indiceSeleccionado == 5) ? InterfazConsola::colorVerde : ""; }(), ancho / 3, 9 * alto / 20, ancho, alto);
			InterfazConsola::dibujarArteASCII(LOGO, InterfazConsola::colorVerde, 2 * ancho / 6, -9 * alto / 20, ancho, alto);
			InterfazConsola::dibujarArteASCII(USUARIO, InterfazConsola::colorVerde, dibujarOrigenX(USUARIO) + 5, dibujarOrigenY(USUARIO) + 2, ancho, alto);
			vector<string> energia_cantidad_marco;

			string cantidad_Energia = "ENERGIA: " + to_string(PERSONA_actual->getEnergia());
			devolverVectorConMarco(energia_cantidad_marco, cantidad_Energia, "=", "|| ", " ||");
			vector<string> Energia_user = {
							"    |    ",
							"  \\ | /  ",
							"   \\*/   ",
							"--**O**--",
							"   /*\\   ",
							"  / | \\  ",
							"    |    "
			};

			InterfazConsola::dibujarArteASCII(Energia_user, InterfazConsola::colorVerde, 0, -18 * alto / 40, ancho, alto);
			InterfazConsola::dibujarArteASCII(energia_cantidad_marco, InterfazConsola::colorVerde, 3 * ancho / 40, -18 * alto / 40, ancho, alto);


			if (_kbhit())
			{
				int tecla = _getch();
				if (tecla == 224 || tecla == 0)
				{
					tecla = _getch();
					if (tecla == DERECHA)
					{
						if (indiceBuscar >= 5)
						{
							indiceBuscar = 5;

						}
						else
						{
							indiceBuscar++;
						}
					}
					else if (tecla == IZQUIERDA)
					{
						if (indiceBuscar <= 1)
						{
							indiceBuscar = 1;
						}
						else
						{
							indiceBuscar--;
						}
					}



				}
				else
				{
					if (tecla == ENTER && indiceSeleccionado != indiceBuscar)
					{
						indiceSeleccionado = indiceBuscar;
						Console::Clear();
						if (indiceSeleccionado == 2)
						{

							Ranking::mostrarRanking(RANKING_GLOBAL, PERSONA_actual, ancho, alto);
						}
					}
					else if (tecla == ESC)
					{
						break;
						//salir
					}
					else if (tecla == '8' && indiceSeleccionado == 3)
					{
						Tienda::intentarComprarEnergia(PERSONA_actual, ancho, alto, 0.45f, 0.5f);
					}
					else if (tecla == '2' && indiceSeleccionado == 1)
					{
						APRENDER_IDIOMA();
						Console::Clear();
					}
					else if (tecla == '7' && indiceSeleccionado == 2)
					{
						//LISTAR(ancho, alto);
						Ranking::listarPersonalizado(PERSONAS_lista, ancho, alto);
						Console::Clear();
						Ranking::mostrarRanking(RANKING_GLOBAL, PERSONA_actual, ancho, alto);
					}
					else if (tecla == '4' && indiceSeleccionado == 1)
					{
						// Abrir diccionario
						abrirDiccionarioInteractivo();
						Console::Clear();
					}
					else if (tecla == '5' && indiceSeleccionado == 4)
					{
						abrirComunidadInteractiva(); // Llama a la red social
						Console::Clear();
					}
					else if (tecla == '7' && indiceSeleccionado == 3)
					{
						abrirCatalogoInteractivo();
						Console::Clear();
					}
				}
			}
			// pantalla funcionamiento pestañas
			if (indiceSeleccionado == 1)
			{
				InterfazConsola::escribirCentrado("Bienvenido a la seccion de APRENDER!", ancho, alto, 0.5f, 0, InterfazConsola::colorVerde);
				InterfazConsola::escribirCentrado("[2] Para empezar las lecciones", ancho, alto, 0.5f, 1, InterfazConsola::colorVerde);
				InterfazConsola::escribirCentrado("[4] Para buscar en diccionario", ancho, alto, 0.5f, 2, InterfazConsola::colorVerde);
			}
			else if (indiceSeleccionado == 2)
			{
				InterfazConsola::dibujarArteASCII(RANKING_TOP_5, InterfazConsola::colorAmarillo, 0, -14 * alto / 40, ancho, alto);
				
			}
			else if (indiceSeleccionado == 3)
			{

				string cantidad_KIWIS = "KIWIS: " + to_string(PERSONA_actual->getMonedaKiwi());
				vector<string> KIWIS_user;
				devolverVectorConMarco(KIWIS_user, cantidad_KIWIS, "-", "| ", " |");
				InterfazConsola::dibujarArteASCII(KIWIS_user, InterfazConsola::colorVerde, dibujarOrigenX(KIWIS_user) + 5, dibujarOrigenY(KIWIS_user) + 6, ancho, alto);

				InterfazConsola::dibujarArteASCII(TIENDA_Energia_Item, InterfazConsola::colorVerde, 0, 0, ancho, alto);
				InterfazConsola::escribirCentrado("Mostrar más items [Presione 7]", ancho, alto, 0.7f, 6, InterfazConsola::colorVerde);


				// TIENDA
			}
			else if (indiceSeleccionado == 4)
			{



				vector<string> nombreUSUARIO;
				string nombreUsuario = "USUARIO: " + PERSONA_actual->getNombreUsuario(); // aqui se define el nobre de usuario
				devolverVectorConMarco(nombreUSUARIO, nombreUsuario, "=", "|| ", " ||");

				vector<string> idiomaUSUARIO;
				string nombreIdioma = "IDIOMA: " + PERSONA_actual->getIdiomas(); // aqui se define el nobre de usuario
				devolverVectorConMarco(idiomaUSUARIO, nombreIdioma, "=", "|| ", " ||");

				vector<string> expUSUARIO;
				string cantidadExp = "EXP: +" + to_string(PERSONA_actual->getExperiencia()); // aqui se define el nobre de usuario
				devolverVectorConMarco(expUSUARIO, cantidadExp, "=", "|| ", " ||");

				vector<string> medallaUNIDAD1_igl;
				string medalla1U_igl = "___/<^ MEDALLA U1 IGL ^>\\___";
				devolverVectorConMarco(medallaUNIDAD1_igl, medalla1U_igl, "~", "|| ", " ||");

				vector<string> medallaUNIDAD2_igl;
				string medalla2U_igl = "___/<^ MEDALLA U2 IGL ^>\\___";
				devolverVectorConMarco(medallaUNIDAD2_igl, medalla2U_igl, "~", "|| ", " ||");

				vector<string> medallaUNIDAD1_alem;
				string medalla1U_alem = "___/<^ MEDALLA U1 ALEM ^>\\___";
				devolverVectorConMarco(medallaUNIDAD1_alem, medalla1U_alem, "~", "|| ", " ||");

				vector<string> medallaUNIDAD2_alem;
				string medalla2U_alem = "___/<^ MEDALLA U2 ALEM ^>\\___";
				devolverVectorConMarco(medallaUNIDAD2_alem, medalla2U_alem, "~", "|| ", " ||");


				InterfazConsola::dibujarArteASCII(nombreUSUARIO, InterfazConsola::colorVerde, 0, -5 * alto / 20, ancho, alto);
				InterfazConsola::dibujarArteASCII(idiomaUSUARIO, InterfazConsola::colorVerde, 0, -3 * alto / 20, ancho, alto);
				InterfazConsola::dibujarArteASCII(expUSUARIO, InterfazConsola::colorVerde, 0, 0, ancho, alto);

				InterfazConsola::dibujarArteASCII(medallaUNIDAD1_igl, [&]() {return PERSONA_actual->getMedallaU1INGLES() ? InterfazConsola::colorAzul : InterfazConsola::colorPlomo; }(), -3 * ancho / 40, 2 * alto / 20, ancho, alto);
				InterfazConsola::dibujarArteASCII(medallaUNIDAD2_igl, [&]() {return PERSONA_actual->getMedallaU2INGLES() ? InterfazConsola::colorAzul : InterfazConsola::colorPlomo; }(), 3 * ancho / 40, 2 * alto / 20, ancho, alto);

				InterfazConsola::dibujarArteASCII(medallaUNIDAD1_alem, [&]() {return PERSONA_actual->getMedallaU1ALEMAN() ? InterfazConsola::colorAzul : InterfazConsola::colorPlomo; }(), -3 * ancho / 40, 4 * alto / 20, ancho, alto);
				InterfazConsola::dibujarArteASCII(medallaUNIDAD2_alem, [&]() {return PERSONA_actual->getMedallaU2ALEMAN() ? InterfazConsola::colorAzul : InterfazConsola::colorPlomo; }(), 3 * ancho / 40, 4 * alto / 20, ancho, alto);
				InterfazConsola::escribirCentrado("Amistades [Presione 5]", ancho, alto, 0.7f, 6, InterfazConsola::colorVerde);

				//PERFIL
			}
			else if (indiceSeleccionado == 5)
			{

				vector<string> ESTAS_S_D_C_SESION = {
					" __ _____ _  __    __ __ __    _  _     _  __    __ __ _  _  _  _     __ __ _____ _    ",
					"|_ (_  | |_|(_    (_ |_ /__| ||_)/ \\   | \\|_    /  |_ |_)|_)|_||_)   (_ |_ (_  | / \\|\\|",
					"|____) | | |__)   __)|__\\_||_|| \\\\_/   |_/|__   \\__|__| \\| \\| || \\   __)|____)_|_\\_/| |"

				};
				vector<string> SI = {
				"-----   __ ___",
				"| 1 |  (_   | ",
				"-----  __) _|_",
				};
				vector<string> NO = {
				"-----       _ ",
				"| 2 |  |\\| / \\",
				"-----  | | \\_/"
				};
				InterfazConsola::dibujarArteASCII(ESTAS_S_D_C_SESION, InterfazConsola::colorVerde, 0, -alto / 10, ancho, alto);
				InterfazConsola::dibujarArteASCII(SI, InterfazConsola::colorVerde, -ancho / 20, +alto / 10, ancho, alto);
				InterfazConsola::dibujarArteASCII(NO, InterfazConsola::colorVerde, +ancho / 20, +alto / 10, ancho, alto);

				char opcionCerrar;
				while (true)
				{
					opcionCerrar = _getch();
					if (opcionCerrar == '1') {
						//GUARDAMOS EL PROGRESO AL CERRAR SESION 
						guardarPersonas();
						guardarComunidad(); // <--- NUEVO
						PERSONA_actual = nullptr; // Limpiamos la sesion actual
						return;
					}
					else if (opcionCerrar == '2' || opcionCerrar == ESC)
					{
						indiceSeleccionado = 1;

						Console::Clear();
						break;

					}
				}


			}

		}



	}
};



int main()
{
	
	KiwilingoApp aplicacion;
	aplicacion.Empezar();

	return 0;
}
