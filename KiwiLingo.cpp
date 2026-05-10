#include "pch.h"
#include "KiwilingoApp.h"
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

		int n = nodos.size();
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
		this->energia = 15;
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
			cin >> op;
			// ---> CONVERSIÓN A MINÚSCULA AQUÍ <---
			op = tolower(op);
			int fallo = administrar_cola(op);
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
			cin >> op;
			// ---> CONVERSIÓN A MINÚSCULA AQUÍ <---
			op = tolower(op);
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
		if (p->getMonedaKiwi() >= 10) {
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
	static void mostrarRanking(ListaDoble<Persona*>& PERSONAS_lista, Persona*& PERSONA_actual, int  ancho, int alto) {
		// 1. Para ordenar a los usuarios de MAYOR a MENOR experiencia:
		PERSONAS_lista.ordenar([](Persona* a, Persona* b) {
			return a->getExperiencia() > b->getExperiencia(); // Cambia el < para invertir orden
			});

		bool dentroDelTop = false;

		// 1. Mostrar el TOP 5
		// Agregamos la validación i < PERSONAS_lista.longitud() por si hay menos de 5 personas registradas
		for (uint i = 0; i < 5 && i < PERSONAS_lista.longitud(); i++)
		{
			Persona** temp = PERSONAS_lista.obtenerPos(i);
			if (temp != nullptr)
			{
				Persona* actual = *temp;

				// ¡Truco Pro! Comparamos directamente los punteros en lugar de los strings
				if (actual == PERSONA_actual)
				{
					dentroDelTop = true;

					InterfazConsola::escribirEnPantalla("TU PUESTO <[ " + to_string(i + 1) + " ]> : " + actual->getNombreUsuario(), ancho, alto, 0.45f, i * 0.1f + 0.25f, 0, InterfazConsola::colorAzul);
					InterfazConsola::escribirEnPantalla("EXP : " + to_string(actual->getExperiencia()), ancho, alto, 0.45f, i * 0.1f + 0.25f, 1, InterfazConsola::colorAzul);
					InterfazConsola::escribirEnPantalla("IDIOMA: " + actual->getIdiomas(), ancho, alto, 0.45f, i * 0.1f + 0.25f, 2, InterfazConsola::colorAzul);
				}
				else
				{
					InterfazConsola::escribirEnPantalla("TOP <[ " + to_string(i + 1) + " ]> : " + actual->getNombreUsuario(), ancho, alto, 0.45f, i * 0.1f + 0.25f, 0, InterfazConsola::colorVerdeAgua);
					InterfazConsola::escribirEnPantalla("EXP : " + to_string(actual->getExperiencia()), ancho, alto, 0.45f, i * 0.1f + 0.25f, 1, InterfazConsola::colorVerdeAgua);
					InterfazConsola::escribirEnPantalla("IDIOMA: " + actual->getIdiomas(), ancho, alto, 0.45f, i * 0.1f + 0.25f, 2, InterfazConsola::colorVerdeAgua);
				}


			}
		}

		// 2. Si no está en el Top 5, lo mostramos abajo
		if (!dentroDelTop && PERSONA_actual != nullptr)
		{
			int miPuesto = PERSONAS_lista.obtenerPuesto(PERSONA_actual);

			if (miPuesto != -1) {
				// Dibujamos un separador para que se note que saltamos lugares en el ranking
				InterfazConsola::escribirEnPantalla("-------------------------------------------------", ancho, alto, 0.40f, 5 * 0.1f + 0.25f, 0, InterfazConsola::colorAmarillo);

				// Dibujamos la posición actual del usuario (usamos el índice 6 para bajar más en la Y)
				InterfazConsola::escribirEnPantalla("TU PUESTO <[ " + to_string(miPuesto) + " ]> : " + PERSONA_actual->getNombreUsuario(), ancho, alto, 0.45f, 6 * 0.1f + 0.25f, 0);
				InterfazConsola::escribirEnPantalla("EXP : " + to_string(PERSONA_actual->getExperiencia()), ancho, alto, 0.45f, 6 * 0.1f + 0.25f, 1);
				InterfazConsola::escribirEnPantalla("IDIOMA: " + PERSONA_actual->getIdiomas(), ancho, alto, 0.45f, 6 * 0.1f + 0.25f, 2);
			}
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
			int pageSize = 20; // Límite de usuarios por página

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
				PERSONAS_lista.ordenarQuick([](Persona* a, Persona* b) { return a->getExperienciaAleman() > b->getExperienciaAleman(); });
				vector<Persona*> temp = filtrarUsuarios([](Persona* p) { return p->getAlemanActivo_o_no(); });
				imprimirPaginado("TOPS EN ALEMAN", temp, 2);
				break;
			}
			case 3: { // ShellSort + Inglés
				PERSONAS_lista.ordenarShell([](Persona* a, Persona* b) { return a->getExperienciaIngles() > b->getExperienciaIngles(); });
				vector<Persona*> temp = filtrarUsuarios([](Persona* p) { return p->getInglesActivo_o_no(); });
				imprimirPaginado("TOPS EN INGLES", temp, 1);
				break;
			}
			case 4: { // MergeSort + Ambos
				PERSONAS_lista.ordenar([](Persona* a, Persona* b) { return a->getExperiencia() > b->getExperiencia(); });
				vector<Persona*> temp = filtrarUsuarios([](Persona* p) { return p->getAlemanActivo_o_no() && p->getInglesActivo_o_no(); });
				imprimirPaginado("TOPS BILINGUES (AMBOS IDIOMAS)", temp, 0);
				break;
			}
			case 5: { // Alfabético
				PERSONAS_lista.ordenarQuick([](Persona* a, Persona* b) { return a->getNombreUsuario() < b->getNombreUsuario(); });
				vector<Persona*> temp = filtrarUsuarios([](Persona* p) { return true; });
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
	Persona* PERSONA_actual = nullptr;
	Curso* cursoIngles;
	Curso* cursoAleman;
	Leccion* leccion;
	Pila<string> historial_ventanas;
	const int unidades_por_idioma = 2;
	const string ARCHIVO_PERSONAS = "Personas.txt";
	vector<string> nombres_leccion_EN = { "EN_Leccion_1.1.txt" , "EN_Leccion_1.2.txt" , "EN_Leccion_2.1.txt", "EN_Leccion_2.2.txt" };
	vector<string> nombres_leccion_AL = { "AL_Leccion_1.1.txt" , "AL_Leccion_1.2.txt" , "AL_Leccion_2.1.txt", "AL_Leccion_2.2.txt" };



int main()
{
	KiwilingoApp aplicacion;
	aplicacion.Empezar();
	return 0;
}
