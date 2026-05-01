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
			// Tip: Quitamos el \'endl\' al final. Con gotoxy no es necesario y puede romper el formato.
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




template <class T>
class ListaDoble {
private:
	// 1. EL NODO (Doble Enlace)
	struct Nodo {
		T elemento;
		Nodo* sig; // Puntero al siguiente
		Nodo* ant; // Puntero al anterior

		// Constructor del nodo
		Nodo(T e, Nodo* s = nullptr, Nodo* a = nullptr) : elemento(e), sig(s), ant(a) {}
	};

	Nodo* ini; // Apunta al primer elemento
	Nodo* fin; // Apunta al último elemento (Permite inserción O(1))
	uint lon;  // Cantidad de elementos
	// Función auxiliar privada que hace el trabajo recursivo
	T* buscarRecursivoAux(Nodo* nodoActual, function<bool(T)> criterio) {
		// Caso Base 1: Llegamos al final de la lista sin encontrarlo
		if (nodoActual == nullptr) {
			return nullptr;
		}
		// Caso Base 2: ¡Lo encontramos!
		if (criterio(nodoActual->elemento)) {
			return &(nodoActual->elemento);
		}
		// Caso Recursivo: Buscamos en el siguiente nodo
		return buscarRecursivoAux(nodoActual->sig, criterio);
	}

	// 1. DIVIDIR: Encuentra el punto medio de la lista usando el algoritmo de "Liebre y Tortuga"
	Nodo* obtenerMitad(Nodo* cabeza) {
		if (cabeza == nullptr || cabeza->sig == nullptr) return cabeza;

		Nodo* lento = cabeza;
		Nodo* rapido = cabeza->sig;

		// El rápido avanza 2 pasos, el lento 1. Cuando el rápido llega al final, el lento está en medio.
		while (rapido != nullptr && rapido->sig != nullptr) {
			lento = lento->sig;
			rapido = rapido->sig->sig;
		}
		return lento;
	}

	// 2. MEZCLAR: Toma dos sub-listas ordenadas y las une en una sola lista ordenada
	Nodo* unirListas(Nodo* izq, Nodo* der, function<bool(T, T)> criterio) {
		// Casos base: si una lista está vacía, retornamos la otra
		if (izq == nullptr) return der;
		if (der == nullptr) return izq;

		Nodo* resultado = nullptr;

		// Evaluamos el criterio (la lambda). Ej: si izq < der
		if (criterio(izq->elemento, der->elemento)) {
			resultado = izq;
			// Llamada recursiva para el siguiente nodo
			resultado->sig = unirListas(izq->sig, der, criterio);
		}
		else {
			resultado = der;
			// Llamada recursiva para el siguiente nodo
			resultado->sig = unirListas(izq, der->sig, criterio);
		}
		return resultado;
	}

	// 3. FUNCIÓN RECURSIVA PRINCIPAL
	Nodo* mergeSort(Nodo* cabeza, function<bool(T, T)> criterio) {
		// Caso base: si la lista está vacía o solo tiene un elemento
		if (cabeza == nullptr || cabeza->sig == nullptr) {
			return cabeza;
		}

		// Dividimos la lista en dos mitades
		Nodo* mitad = obtenerMitad(cabeza);
		Nodo* siguienteDeMitad = mitad->sig;

		// Rompemos el enlace para separar físicamente las dos listas
		mitad->sig = nullptr;

		// Llamadas recursivas para ordenar cada mitad individualmente
		Nodo* izqOrdenada = mergeSort(cabeza, criterio);
		Nodo* derOrdenada = mergeSort(siguienteDeMitad, criterio);

		// Mezclamos las dos mitades ya ordenadas y retornamos la nueva cabeza
		return unirListas(izqOrdenada, derOrdenada, criterio);
	}

	// 4. MANTENIMIENTO: Repara la integridad estructural de la Lista Doble
	void reconstruirPunteros() {
		if (ini == nullptr) return;

		Nodo* actual = ini;
		actual->ant = nullptr; // El primer nodo no tiene anterior

		// Recorremos la lista hacia adelante para reconstruir los 'ant'
		while (actual->sig != nullptr) {
			actual->sig->ant = actual;
			actual = actual->sig;
		}

		// El último nodo que visitamos se convierte en el nuevo 'fin'
		fin = actual;
	}
public:
	// 2. CONSTRUCTOR Y DESTRUCTOR
	ListaDoble() : ini(nullptr), fin(nullptr), lon(0) {}

	~ListaDoble() {
		Nodo* aux = ini;
		while (aux != nullptr) {
			Nodo* temp = aux;
			aux = aux->sig;
			delete temp;
		}
	}

	// 3. MÉTODOS BÁSICOS
	uint longitud() { return lon; }
	bool esVacia() { return lon == 0; }

	// 4. INSERCIÓN OPTIMIZADA O(1)
	void agregaFinal(T elem) {
		Nodo* nuevo = new Nodo(elem);
		if (esVacia()) {
			ini = fin = nuevo; // El primero es también el último
		}
		else {
			fin->sig = nuevo;  // El antiguo último apunta al nuevo
			nuevo->ant = fin;  // El nuevo apunta hacia atrás al antiguo último
			fin = nuevo;       // El nuevo se convierte en el fin oficial
		}
		lon++;
	}

	// 5. OBTENCIÓN CON SEGURIDAD Y OPTIMIZACIÓN O(n/2)
	T* obtenerPos(uint pos) {
		if (pos >= lon) {
			return nullptr; // Si piden algo fuera de límite, devolvemos "nada"
		}

		Nodo* aux;
		if (pos > lon / 2) {
			aux = fin;
			for (uint i = lon - 1; i > pos; i--) aux = aux->ant;
		}
		else {
			aux = ini;
			for (uint i = 0; i < pos; i++) aux = aux->sig;
		}

		return &(aux->elemento); // Devolvemos la dirección de memoria
	}

	// 6. ELIMINACIÓN QUIRÚRGICA (Crucial para listas dobles)
	void eliminarPos(uint pos) {
		if (pos >= lon) return;

		Nodo* aux = ini;

		// Si es el único elemento
		if (lon == 1) {
			ini = fin = nullptr;
		}
		// Si eliminamos el primero
		else if (pos == 0) {
			ini = ini->sig;
			ini->ant = nullptr;
		}
		// Si eliminamos el último
		else if (pos == lon - 1) {
			aux = fin;
			fin = fin->ant;
			fin->sig = nullptr;
		}
		// Si eliminamos uno en el medio
		else {
			for (uint i = 0; i < pos; i++) aux = aux->sig;
			aux->ant->sig = aux->sig; // El anterior salta al siguiente
			aux->sig->ant = aux->ant; // El siguiente salta al anterior
		}

		delete aux;
		lon--;
	}

	
	T* buscar(function<bool(T)> criterio) {
		return buscarRecursivoAux(ini, criterio);
	}
	// ==========================================================
	// 8. CLASE ITERADOR ANIDADA 
	// Esto permite usar ciclos \'for (auto i : miLista)\'
	// ==========================================================
	class Iterador {
	private:
		Nodo* actual;
	public:
		Iterador(Nodo* nodo) : actual(nodo) {}

		// Sobrecarga del operador ++ (Avanzar)
		Iterador& operator++() {
			if (actual) actual = actual->sig;
			return *this;
		}

		// Sobrecarga del operador * (Obtener valor)
		T& operator*() { return actual->elemento; }

		// Sobrecarga del operador != (Comparar fin)
		bool operator!=(const Iterador& otro) const { return actual != otro.actual; }
	};

	// Métodos para que el Iterador sepa dónde empezar y terminar
	Iterador begin() { return Iterador(ini); }
	Iterador end() { return Iterador(nullptr); }



	// Método para obtener el ranking numérico (índice + 1)
	int obtenerPuesto(T elementoABuscar) {
		int puesto = 1;
		Nodo* aux = ini;
		while (aux != nullptr) {
			// Comparamos directamente los punteros. Si son el mismo objeto en memoria, es este.
			if (aux->elemento == elementoABuscar) {
				return puesto;
			}
			aux = aux->sig;
			puesto++;
		}
		return -1; // Por si ocurre un error y no está en la lista
	}

	// Método "envoltura" (wrapper) principal que inicia el Merge Sort
	void ordenar(function<bool(T, T)> criterio) {
		if (lon < 2) return; // Si hay 0 o 1 elemento, ya está ordenado

		// Llamamos a la función recursiva principal pasando el inicio de la lista
		ini = mergeSort(ini, criterio);

		// Después de que los punteros "sig" se ordenaron, reconstruimos los punteros "ant" y el "fin"
		reconstruirPunteros();
	}

};

class Progreso {
private:
	vector<vector<bool>> matriz;
public:
	Progreso() {
		// 2 idiomas, 6 estados por idioma
		matriz = vector<vector<bool>>(2, vector<bool>(6, false));
	}
	bool get(int idioma, int index) { return matriz[idioma][index]; }
	void set(int idioma, int index, bool val) { matriz[idioma][index] = val; }
	vector<vector<bool>>& getMatriz() { return matriz; }
};

class Persona {
private:
	string nombre_usuario;
	string contrasena;
	int experiencia;
	int monedaKiwi;
	int energia;

	vector < vector<bool >> progreso = {
		// esta llevando el curso[0][0] / completo el curso[0][1] / Unidad_1_activo[0][2]/ Unidad_2_activo[0][3] / Leccion_1_activo [0][4]/ Leccion_2_activo[0][5]
		/*Ingles*/	{false, false, false, false, false, false},
		// esta llevando el curso[1][0] / completo el curso[1][1] / Unidad_1_activo[1][2]/ Unidad_2_activo[1][3] / Leccion_1_activo [1][4]/ Leccion_2_activo[1][5]
		/*Aleman*/	{false, false, false, false, false, false}
	};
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
		this->monedaKiwi = 5; // PRUEBA REALIDAD 5
		this->energia = 15;
	}
	string getNombreUsuario() { return nombre_usuario; }
	string getIdiomas() { 
		if (progreso[0][0] && progreso[1][0])
		{
			return "Ingles / Aleman";
		}
		if (progreso[0][0])
		{
			return "Ingles";
		}
		if (progreso[1][0])
		{
			return "Aleman";
		}
		
		return "Ninguno";
	}
	string getContrasena() { return contrasena; }
	int getExperiencia() { return experiencia; }
	int getMonedaKiwi() { return monedaKiwi; }
	int getEnergia() { return energia; }

	bool getMedallaU1INGLES() {
		return progreso[0][3];
	}
	bool getMedallaU2INGLES() {
		return progreso[0][1];
	}
	bool getMedallaU1ALEMAN() {
		return progreso[1][3];
	}
	bool getMedallaU2ALEMAN() {
		return progreso[1][1];
	}
	
	void setAgregarExperiencia(int exp) { experiencia += exp; }
	void setAgregarMonedaKiwi(int moneda) { monedaKiwi += moneda; }
	void setActivarIngles() {
		progreso[0][0] = true;
	}
	void setActivarAleman() {
		progreso[1][0] = true;
	}
	void setCompletarCursoIngles() {
		progreso[0][1] = true;
	}
	void setCompletarCursoAleman() {
		progreso[1][1] = true;
	}
	void setActivarUnidadInglesPorNumero(int unidad_numero) {
		if (unidad_numero == 1) {
			progreso[0][2] = true;
		}
		else if (unidad_numero == 2) {
			progreso[0][3] = true;
		}
	}
	void setActivarUnidadAlemanPorNumero(int unidad_numero) {
		if (unidad_numero == 1) {
			progreso[1][2] = true;
		}
		else if (unidad_numero == 2) {
			progreso[1][3] = true;
		}
	}
	void setActivarLeccionInglesPorNumero(int leccion_numero) {
		if (leccion_numero == 1) {
			progreso[0][4] = true;
		}
		else if (leccion_numero == 2) {
			progreso[0][5] = true;
		}
	}
	void setActivarLeccionAlemanPorNumero(int leccion_numero) {
		if (leccion_numero == 1) {
			progreso[1][4] = true;
		}
		else if (leccion_numero == 2) {
			progreso[1][5] = true;
		}
	}
	void setEnergiaInfinita() { energia = 9999; monedaKiwi -= 10; }

	void gastarEnergia(int costo) {
		if (energia < 9000) { // Si no compró la energía infinita
			energia -= costo;
		}
	}

	void setDesactivarLeccionInglesPorNumero(int leccion_numero) {
		if (leccion_numero == 2) {
			progreso[0][5] = false;
		}
	}
	void setDesactivarLeccionAlemanPorNumero(int leccion_numero) {
		if (leccion_numero == 2) {
			progreso[1][5] = false;
		}
	}

	bool getInglesActivo_o_no() { return progreso[0][0]; }
	bool getAlemanActivo_o_no() { return progreso[1][0]; }
	bool getSe_completoCursoIngles_o_no() { return progreso[0][1]; }
	bool getSe_completoCursoAleman_o_no() { return progreso[1][1]; }
	bool getUnidadInglesActivo_o_no(int unidad_numero) {
		if (unidad_numero == 1) {
			return progreso[0][2];
		}
		else if (unidad_numero == 2) {
			return progreso[0][3];
		}
		return false; // Si el número de unidad no es válido, devolvemos false
	}
	bool getUnidadAlemanActivo_o_no(int unidad_numero) {
		if (unidad_numero == 1) {
			return progreso[1][2];
		}
		else if (unidad_numero == 2) {
			return progreso[1][3];
		}
		return false; // Si el número de unidad no es válido, devolvemos false
	}
	bool getLeccionInglesActivo_o_no(int leccion_numero) {
		if (leccion_numero == 1) {
			return progreso[0][4];
		}
		else if (leccion_numero == 2) {
			return progreso[0][5];
		}
		return false; // Si el número de lección no es válido, devolvemos false
	}
	bool getLeccionAlemanActivo_o_no(int leccion_numero) {
		if (leccion_numero == 1) {
			return progreso[1][4];
		}
		else if (leccion_numero == 2) {
			return progreso[1][5];
		}
		return false; // Si el número de lección no es válido, devolvemos false
	}
	
	// Convierte la Persona a una línea de texto con delimitador '|'
	string serializar() {
		stringstream ss;
		ss << nombre_usuario << "|"
			<< contrasena << "|"
			<< experiencia << "|"
			<< monedaKiwi << "|"
			<< energia << "|";

		// Guardamos el progreso linealmente (primero inglés, luego alemán)
		for (int i = 0; i < progreso.size(); i++) {
			for (int j = 0; j < progreso[i].size(); j++) {
				// Escribimos 1 si es true, 0 si es false para ahorrar espacio
				ss << (progreso[i][j] ? "1" : "0");
				// No agregamos delimitador al último elemento
				if (!(i == progreso.size() - 1 && j == progreso[i].size() - 1)) {
					ss << "|";
				}
			}
		}
		return ss.str();
	}

	// Carga los datos de un vector de strings (resultado de leer el archivo)
	void deserializar(vector<string>& datosLinea) {
		if (datosLinea.size() >= 17) { // Asegurarnos de que tiene todas las columnas
			nombre_usuario = datosLinea[0];
			contrasena = datosLinea[1];
			experiencia = stoi(datosLinea[2]);
			monedaKiwi = stoi(datosLinea[3]);
			energia = stoi(datosLinea[4]);

			// Reconstruimos el progreso
			int index = 5; // Empezamos en la columna 5
			for (int i = 0; i < progreso.size(); i++) {
				for (int j = 0; j < progreso[i].size(); j++) {
					progreso[i][j] = (datosLinea[index] == "1");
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
	void push(T valor) {
		Nodo<T>* nuevo = new Nodo<T>(valor);
		nuevo->siguiente = cima;
		cima = nuevo;
	}
	~Pila() {
		while (cima != nullptr) {
			pop();
		}
	}
	void pop() {
		if (cima == nullptr) return;
		Nodo<T>* temp = cima;
		cima = cima->siguiente;
		delete temp;
	}
	T top() {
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
	void enqueue(T valor) {
		Nodo<T>* nuevo = new Nodo<T>(valor);
		if (final == nullptr) {
			frente = final = nuevo;
			return;
		}
		final->siguiente = nuevo;
		final = nuevo;
	}
	void dequeue() {
		if (frente == nullptr) return;
		Nodo<T>* temp = frente;
		frente = frente->siguiente;
		if (frente == nullptr)
			final = nullptr;
		delete temp;
	}
	T front() {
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
			ejercicios.enqueue(banco_preguntas[i]);
		}
	}

	int administrar_cola(char respuesta_usuario) {
		Ejercicio temp = ejercicios.front();

		if (!temp.verificar_respuesta(respuesta_usuario)) {
			ejercicios.enqueue(temp); //Si responde INCORRECTAMENTE, se vuelve a agregar el ejercicio al final de la cola
			ejercicios.dequeue();
			return 1;
		}
		else {
			ejercicios.dequeue(); //Caso contrario, se elimina el ejercicio de la cola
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

			Ejercicio temp = ejercicios.front();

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
			Ejercicio temp = ejercicios.front();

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

//class Tienda {
//public:
//	static void intentarComprarEnergia(Persona* p, int ancho, int alto, float propX, float propY) {
//		if (p->getMonedaKiwi() >= 10) {
//			p->setEnergiaInfinita();
//			InterfazConsola::escribirEnPantalla("¡Compra exitosa! Energia Infinita activada.", ancho, alto, propX, propY, 12, InterfazConsola::cVerde + InterfazConsola::tNegrita);
//		}
//		else {
//			InterfazConsola::escribirEnPantalla("No tienes suficientes KIWIS (Cuesta 10).", ancho, alto, propX, propY, 12, InterfazConsola::cRojo);
//		}
//		Sleep(1500);
//	}
//};
//
//class Medalla {
//private:
//	string nombre;
//	string arte;
//	bool desbloqueada;
//public:
//	Medalla(string n, string a) : nombre(n), arte(a), desbloqueada(false) {}
//	void setDesbloqueada(bool estado) { desbloqueada = estado; }
//
//	void dibujar(int offsetX, int offsetY, int ancho, int alto) {
//		vector<string> vecArte;
//		string marco;
//		for (int i = 0; i < arte.size() + 6; i++) marco += "~";
//		vecArte.push_back(marco);
//		vecArte.push_back("|| " + arte + " ||");
//		vecArte.push_back(marco);
//
//		string color = desbloqueada ? InterfazConsola::cAzul : InterfazConsola::cPlomo;
//		InterfazConsola::dibujarArteASCII(vecArte, color, offsetX, offsetY, ancho, alto);
//	}
//};


//ListaDoble<Persona*> PERSONAS_lista;

//main.cpp======================================================================000
//vector<Unidad*> Ingles;
//vector<Unidad*> Aleman;






void inicializar_unidades() {
	Ingles.push_back(new Unidad("Ingles", true));
	for (int i = 0; i < unidades_por_idioma; i++) {
		Ingles.push_back(new Unidad("Ingles", false));
	}

	Aleman.push_back(new Unidad("Aleman", true));
	for (int i = 0; i < unidades_por_idioma; i++) {
		Aleman.push_back(new Unidad("Aleman", false));
	}
}






//main.cpp======================================================================000


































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
			}
		}
	}


	void inyectarUsuariosPrueba() {

		vector<string> usuariosBase = {
			"NEYER", "JUAN", "MARIA", "SATO", "PEPE", "ANITA",
			"CARLOS", "LAURA", "JULIAN", "SOFIA", "MATHEO", "ROBERTO"
		};


		random_device rd;
		mt19937 generador(rd());
		uniform_int_distribution<int> distribucionNombres(0, usuariosBase.size() - 1);
		uniform_int_distribution<int> distribucionExp(10, 90);

		for (uint i = 0; i < 20; i++)
		{
			int indiceAleatorio = distribucionNombres(generador);
			if (usuariosBase[indiceAleatorio].empty())
			{
				continue;
			}
			Persona* nuevaPersona = new Persona(usuariosBase[indiceAleatorio], "12345");
			usuariosBase[indiceAleatorio] = "";

			nuevaPersona->setActivarIngles();
			nuevaPersona->setActivarUnidadInglesPorNumero(1);
			nuevaPersona->setActivarLeccionInglesPorNumero(1);
			nuevaPersona->setActivarAleman();
			nuevaPersona->setActivarUnidadAlemanPorNumero(1);
			nuevaPersona->setActivarLeccionAlemanPorNumero(1);

			// Le asignamos la experiencia aleatoria 
			nuevaPersona->setAgregarExperiencia(distribucionExp(generador));

			PERSONAS_lista.agregaFinal(nuevaPersona);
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

		// Obtenemos el tamaño para la interfaz visual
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
					historial_ventanas.push(ventana_actual);
					ventana_actual = "v_idioma";
				}
			}
			else if (ventana_actual == "v_idioma") {
				if (op == '1') {
					// VALIDACIÓN: ¿Tiene el curso de Inglés activo?
					if (PERSONA_actual->getInglesActivo_o_no()) {
						historial_ventanas.push(ventana_actual);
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
						historial_ventanas.push(ventana_actual);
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
						historial_ventanas.push(ventana_actual);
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
								PERSONA_actual->setAgregarExperiencia(exp_ganada);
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
					ventana_actual = historial_ventanas.top();
					historial_ventanas.pop();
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
	}
	void Empezar() {
		Console::CursorVisible = false;
		InterfazConsola::ConfigurarConsola();
		system("cls");
		inicializar_unidades();
		cargarPersonas();
		if (PERSONAS_lista.esVacia()) inyectarUsuariosPrueba();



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
				InterfazConsola::escribirCentrado("Gracias por usar KiwiLingo!", InterfazConsola::getConsoleWidth(), InterfazConsola::getConsoleHeight(), 0.5f, 0, InterfazConsola::colorVerde);
				InterfazConsola::escribirCentrado("Presiona cualquier tecla para continuar...", InterfazConsola::getConsoleWidth(), InterfazConsola::getConsoleHeight(), 0.5f, 1, InterfazConsola::colorPlomo);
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



		InterfazConsola::dibujarArteASCII(INICIAR_SESION, InterfazConsola::colorVerde + InterfazConsola::textoParpadeo, 0, -10, ancho, alto);
		InterfazConsola::dibujarArteASCII(REGISTRARSE, "", 0, 0, ancho, alto);
		InterfazConsola::dibujarArteASCII(SALIR, "", 0, 10, ancho, alto);


		while (true)
		{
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

					InterfazConsola::dibujarArteASCII(INICIAR_SESION, [&]() {return (indiceSeleccion == 1) ? InterfazConsola::colorVerde + InterfazConsola::textoParpadeo : ""; }(), 0, -10, ancho, alto);
					InterfazConsola::dibujarArteASCII(REGISTRARSE, [&]() {return (indiceSeleccion == 2) ? InterfazConsola::colorVerde + InterfazConsola::textoParpadeo : ""; }(), 0, 0, ancho, alto);
					InterfazConsola::dibujarArteASCII(SALIR, [&]() {return (indiceSeleccion == 3) ? InterfazConsola::colorVerde + InterfazConsola::textoParpadeo : ""; }(), 0, 10, ancho, alto);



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
			Persona** resultadoBusqueda = PERSONAS_lista.buscar([&](Persona* persona) {
				return persona->getNombreUsuario() == usuario;
				});

			// 2. Verificamos si encontró algo
			if (resultadoBusqueda != nullptr) {
				Persona* temp = *resultadoBusqueda; // Ahora sí es seguro extraer a la Persona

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
			if (PERSONAS_lista.buscar([usuario](Persona* p) { return p->getNombreUsuario() == usuario; }) != nullptr)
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
		if (opcion == 1)
		{
			nuevaPersona->setActivarIngles();
			nuevaPersona->setActivarUnidadInglesPorNumero(1);
			nuevaPersona->setActivarLeccionInglesPorNumero(1);
		}
		else if (opcion == 2)
		{
			nuevaPersona->setActivarAleman();
			nuevaPersona->setActivarUnidadAlemanPorNumero(1);
			nuevaPersona->setActivarLeccionAlemanPorNumero(1);
		}
		else
		{
			nuevaPersona->setActivarIngles();
			nuevaPersona->setActivarUnidadInglesPorNumero(1);
			nuevaPersona->setActivarLeccionInglesPorNumero(1);
			nuevaPersona->setActivarAleman();
			nuevaPersona->setActivarUnidadAlemanPorNumero(1);
			nuevaPersona->setActivarLeccionAlemanPorNumero(1);
		}
		PERSONAS_lista.agregaFinal(nuevaPersona);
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
							"||                  [8] PARA COMPRAR       {10 KIWIS}                     ||",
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
									}

									InterfazConsola::escribirEnPantalla("TOP <[ " + to_string(i + 1) + " ]> : " + actual->getNombreUsuario(), ancho, alto, 0.45f, i * 0.1f + 0.25f, 0, InterfazConsola::colorVerdeAgua);
									InterfazConsola::escribirEnPantalla("EXP : " + to_string(actual->getExperiencia()), ancho, alto, 0.45f, i * 0.1f + 0.25f, 1, InterfazConsola::colorVerdeAgua);
									InterfazConsola::escribirEnPantalla("IDIOMA: " + actual->getIdiomas(), ancho, alto, 0.45f, i * 0.1f + 0.25f, 2, InterfazConsola::colorVerdeAgua);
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
						}



					}
					else if (tecla == ESC)
					{
						break;
						//salir
					}
					else if (tecla == '8' && indiceSeleccionado == 3)
					{
						if (PERSONA_actual->getMonedaKiwi() >= 10) // precio de kiwis
						{
							PERSONA_actual->setEnergiaInfinita();
						}
						else {
							InterfazConsola::escribirEnPantalla("No tienes suficientes KIWIS.", ancho, alto, 0.45f, 6 * 0.1f + 0.25f, 0, InterfazConsola::colorRojo);
						}
					}
					else if (tecla == '2' && indiceSeleccionado == 1)
					{
						APRENDER_IDIOMA();
						Console::Clear();
					}
				}
			}
			// pantalla funcionamiento pestañas
			if (indiceSeleccionado == 1)
			{
				InterfazConsola::escribirCentrado("Bienvenido a la seccion de APRENDER!", ancho, alto, 0.5f, 0, InterfazConsola::colorVerde);
				InterfazConsola::escribirCentrado("[2] Para empezar", ancho, alto, 0.5f, 1, InterfazConsola::colorVerde);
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

				InterfazConsola::dibujarArteASCII(medallaUNIDAD1_igl, []() {return PERSONA_actual->getMedallaU1INGLES() ? InterfazConsola::colorAzul : InterfazConsola::colorPlomo; }(), -3 * ancho / 40, 2 * alto / 20, ancho, alto);
				InterfazConsola::dibujarArteASCII(medallaUNIDAD2_igl, []() {return PERSONA_actual->getMedallaU2INGLES() ? InterfazConsola::colorAzul : InterfazConsola::colorPlomo; }(), 3 * ancho / 40, 2 * alto / 20, ancho, alto);

				InterfazConsola::dibujarArteASCII(medallaUNIDAD1_alem, []() {return PERSONA_actual->getMedallaU1ALEMAN() ? InterfazConsola::colorAzul : InterfazConsola::colorPlomo; }(), -3 * ancho / 40, 4 * alto / 20, ancho, alto);
				InterfazConsola::dibujarArteASCII(medallaUNIDAD2_alem, []() {return PERSONA_actual->getMedallaU2ALEMAN() ? InterfazConsola::colorAzul : InterfazConsola::colorPlomo; }(), 3 * ancho / 40, 4 * alto / 20, ancho, alto);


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
	
	KiwilingoApp::Empezar();

	return 0;
}
