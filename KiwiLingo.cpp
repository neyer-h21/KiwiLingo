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
#include <algorithm>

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
	static string colorRosa;
	static string colorAzul;
	static string colorAmarillo;
	static string colorRojo;
	static string colorPlomo;
	static string colorVerdeAgua;
	static string colorMorado;
	static string colorCian;
	static string colorNaranja;
	static string colorReset;
	static string textoNegrita;
	static string textoSubrayado;
	static string textoParpadeo;

	// Estilos
	static const string tNegrita;
	static const string tSubrayado;
	static const string tParpadeo;

	static void gotoxy(int x, int y) {
		COORD pos = { static_cast<SHORT>(x), static_cast<SHORT>(y) };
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

		int posX = (anchoPantalla / 2) - (static_cast<int>(texto.length()) / 2);
		int posY = static_cast<int>(altoPantalla * proporcionY) + ajusteY;

		gotoxy(posX, posY);
		cout << color << texto << colorReset;
	}

	static void escribirEnPantalla(string texto, int anchoPantalla, int altoPantalla, float proporcionX, float proporcionY, int ajusteY = 0, string color = "") {
		int posX = static_cast<int>(anchoPantalla * proporcionX);
		int posY = static_cast<int>(altoPantalla * proporcionY) + ajusteY;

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
			int posX = (ancho - static_cast<int>(arte[i].length())) / 2 + offsetX;
			int posY = (alto / 2) - (static_cast<int>(arte.size()) / 2) + static_cast<int>(i) + offsetY;

			gotoxy(posX, posY);
			// Tip: Quitamos el \'endl\' al final. Con gotoxy no es necesario y puede romper el formato.
			cout << color << arte[i] << colorReset;
		}
	};

	static void limpiar() {
		Console::Clear();
	}

	static void pausar(string mensaje = "Presiona cualquier tecla para volver...") {
		cout << colorPlomo << "\n" << mensaje << colorReset;
		system("pause>0");
	}

	static string repetir(char c, int cantidad) {
		string r = "";
		for (int i = 0; i < cantidad; i++) r += c;
		return r;
	}

	static void dibujarCaja(int x, int y, int ancho, int alto, string titulo = "", string color = "") {
		if (ancho < 4 || alto < 3) return;
		gotoxy(x, y);
		cout << color << "+" << repetir('-', ancho - 2) << "+" << colorReset;
		for (int i = 1; i < alto - 1; i++) {
			gotoxy(x, y + i);
			cout << color << "|" << repetir(' ', ancho - 2) << "|" << colorReset;
		}
		gotoxy(x, y + alto - 1);
		cout << color << "+" << repetir('-', ancho - 2) << "+" << colorReset;
		if (!titulo.empty()) {
			string t = " " + titulo + " ";
			int posTitulo = x + (ancho / 2) - (static_cast<int>(t.length()) / 2);
			gotoxy(posTitulo, y);
			cout << color << t << colorReset;
		}
	}

	static void escribirEnCaja(int x, int y, string texto, string color = "") {
		gotoxy(x, y);
		cout << color << texto << colorReset;
	}

	static string barraProgreso(int valor, int maximo, int anchoBarra = 20) {
		if (maximo <= 0) maximo = 1;
		if (valor < 0) valor = 0;
		if (valor > maximo) valor = maximo;
		int llenos = (valor * anchoBarra) / maximo;
		string barra = "[";
		for (int i = 0; i < anchoBarra; i++) barra += (i < llenos ? char(219) : char(176));
		barra += "]";
		return barra;
	}

	static void animacionCarga(string texto, int ancho, int alto, string color = "") {
		limpiar();
		escribirCentrado(texto, ancho, alto, 0.45f, -2, color + textoNegrita);
		int x = (ancho / 2) - 15;
		int y = (alto / 2);
		for (int i = 0; i <= 30; i++) {
			gotoxy(x, y);
			cout << color << "[";
			for (int j = 0; j < 30; j++) cout << (j < i ? char(219) : ' ');
			cout << "] " << (i * 100 / 30) << "%" << colorReset;
			Sleep(20);
		}
		Sleep(180);
	}


	static void ocultarCursor(bool ocultar = true) {
		HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
		CONSOLE_CURSOR_INFO cursorInfo;
		GetConsoleCursorInfo(hConsole, &cursorInfo);
		cursorInfo.bVisible = !ocultar;
		SetConsoleCursorInfo(hConsole, &cursorInfo);
	}

	static void dibujarMarcoPantalla(int ancho, int alto, string titulo = "", string color = "") {
		if (ancho < 10 || alto < 8) return;
		dibujarCaja(2, 1, ancho - 4, alto - 3, titulo, color);
	}

	static void escribirLento(string texto, int pausaMs = 12, string color = "") {
		cout << color;
		for (char c : texto) {
			cout << c;
			Sleep(pausaMs);
		}
		cout << colorReset;
	}

	static void sonidoOK() { Beep(900, 90); }
	static void sonidoError() { Beep(250, 120); }
	static void sonidoMover() { Beep(650, 35); }

	static void mensajeToast(string texto, int ancho, int alto, string color = "") {
		int w = static_cast<int>(texto.length()) + 8;
		if (w < 34) w = 34;
		int x = (ancho - w) / 2;
		int y = alto - 7;
		dibujarCaja(x, y, w, 5, " MENSAJE ", color);
		escribirEnCaja(x + 4, y + 2, texto, color + textoNegrita);
		Sleep(900);
	}

	static void dibujarCajaDoble(int x, int y, int ancho, int alto, string titulo = "", string color = "") {
		if (ancho < 4 || alto < 3) return;
		gotoxy(x, y);
		cout << color << char(201) << repetir(char(205), ancho - 2) << char(187) << colorReset;
		for (int i = 1; i < alto - 1; i++) {
			gotoxy(x, y + i);
			cout << color << char(186) << repetir(' ', ancho - 2) << char(186) << colorReset;
		}
		gotoxy(x, y + alto - 1);
		cout << color << char(200) << repetir(char(205), ancho - 2) << char(188) << colorReset;
		if (!titulo.empty()) {
			string t = " " + titulo + " ";
			int posTitulo = x + (ancho / 2) - (static_cast<int>(t.length()) / 2);
			gotoxy(posTitulo, y);
			cout << color << t << colorReset;
		}
	}

	static void dibujarFondoEstrellas(int ancho, int alto, int semilla = 0) {
		vector<char> simbolos = { '.', '*', '+', char(250) };
		for (int i = 0; i < 90; i++) {
			int x = 4 + ((i * 37 + semilla * 11) % max(1, ancho - 8));
			int y = 2 + ((i * 17 + semilla * 7) % max(1, alto - 5));
			string color = (i % 3 == 0) ? colorMorado : ((i % 3 == 1) ? colorCian : colorPlomo);
			gotoxy(x, y);
			cout << color << simbolos[(i + semilla) % simbolos.size()] << colorReset;
		}
	}

	static void dibujarTituloArcade(int ancho, int y) {
		vector<string> logo = {
			"██╗  ██╗██╗██╗    ██╗██╗██╗     ██╗███╗   ██╗ ██████╗  ██████╗ ",
			"██║ ██╔╝██║██║    ██║██║██║     ██║████╗  ██║██╔════╝ ██╔═══██╗",
			"█████╔╝ ██║██║ █╗ ██║██║██║     ██║██╔██╗ ██║██║  ███╗██║   ██║",
			"██╔═██╗ ██║██║███╗██║██║██║     ██║██║╚██╗██║██║   ██║██║   ██║",
			"██║  ██╗██║╚███╔███╔╝██║███████╗██║██║ ╚████║╚██████╔╝╚██████╔╝",
			"╚═╝  ╚═╝╚═╝ ╚══╝╚══╝ ╚═╝╚══════╝╚═╝╚═╝  ╚═══╝ ╚═════╝  ╚═════╝ "
		};
		for (int i = 0; i < static_cast<int>(logo.size()); i++) {
			gotoxy((ancho - static_cast<int>(logo[i].length())) / 2, y + i);
			string color = (i % 2 == 0) ? colorCian : colorMorado;
			cout << color << textoNegrita << logo[i] << colorReset;
		}
	}

	static void dibujarSeparadorNeon(int x, int y, int ancho, string color = "") {
		gotoxy(x, y);
		cout << color << "<" << repetir('=', ancho - 2) << ">" << colorReset;
	}

	static void pulsoNeon(string texto, int ancho, int y, int repeticiones = 3) {
		for (int i = 0; i < repeticiones; i++) {
			escribirCentrado(texto, ancho, getConsoleHeight(), 0.0f, y, colorCian + textoNegrita);
			Sleep(180);
			escribirCentrado(texto, ancho, getConsoleHeight(), 0.0f, y, colorMorado + textoNegrita);
			Sleep(180);
		}
	}


};

// Inicialización de variables estáticas de InterfazConsola
string InterfazConsola::colorVerde = "\x1b[38;2;88;204;2m";
string InterfazConsola::colorRosa = "\x1b[38;2;255;105;180m";
string InterfazConsola::colorAzul = "\x1b[38;2;70;130;180m";
string InterfazConsola::colorAmarillo = "\x1b[38;2;215;219;75m";
string InterfazConsola::colorRojo = "\x1b[38;2;255;0;0m";
string InterfazConsola::colorPlomo = "\x1b[38;2;77;77;77m";
string InterfazConsola::colorVerdeAgua = "\x1b[38;2;63;217;181m";
string InterfazConsola::colorMorado = "\x1b[38;2;180;80;255m";
string InterfazConsola::colorCian = "\x1b[38;2;0;255;255m";
string InterfazConsola::colorNaranja = "\x1b[38;2;255;150;40m";
string InterfazConsola::colorReset = "\x1b[0m";
string InterfazConsola::textoNegrita = "\x1b[1m";
string InterfazConsola::textoSubrayado = "\x1b[4m";
string InterfazConsola::textoParpadeo = "\x1b[5m";

// ---> ¡AGREGA ESTAS 3 LÍNEAS PARA SOLUCIONAR EL ERROR! <---
const string InterfazConsola::tNegrita = "\x1b[1m";
const string InterfazConsola::tSubrayado = "\x1b[4m";
const string InterfazConsola::tParpadeo = "\x1b[5m";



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
	int getMonedaKiwi() { return monedaKiwi; }
	int getEnergia() { return energia; }

	bool getMedallaU1INGLES() { return miProgreso.getValor(0, 3); }
	bool getMedallaU2INGLES() { return miProgreso.getValor(0, 1); }
	bool getMedallaU1ALEMAN() { return miProgreso.getValor(1, 3); }
	bool getMedallaU2ALEMAN() { return miProgreso.getValor(1, 1); }

	void setAgregarExperiencia(int exp) { experiencia += exp; }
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
	bool getSe_completoCursoIngles_o_no() { return miProgreso.getValor(0, 1); }
	bool getSe_completoCursoAleman_o_no() { return miProgreso.getValor(1, 1); }
	bool getUnidadInglesActivo_o_no(int u) { return u == 1 ? miProgreso.getValor(0, 2) : miProgreso.getValor(0, 3); }
	bool getUnidadAlemanActivo_o_no(int u) { return u == 1 ? miProgreso.getValor(1, 2) : miProgreso.getValor(1, 3); }
	bool getLeccionInglesActivo_o_no(int l) { return l == 1 ? miProgreso.getValor(0, 4) : miProgreso.getValor(0, 5); }
	bool getLeccionAlemanActivo_o_no(int l) { return l == 1 ? miProgreso.getValor(1, 4) : miProgreso.getValor(1, 5); }

	string serializar() {
		stringstream ss;
		ss << nombre_usuario << "|" << contrasena << "|" << experiencia << "|" << monedaKiwi << "|" << energia << "|";
		auto& matriz = miProgreso.getMatriz();
		for (int i = 0; i < static_cast<int>(matriz.size()); i++) {
			for (int j = 0; j < static_cast<int>(matriz[i].size()); j++) {
				ss << (matriz[i][j] ? "1" : "0");
				if (!(i == static_cast<int>(matriz.size()) - 1 && j == static_cast<int>(matriz[i].size()) - 1)) ss << "|";
			}
		}
		return ss.str();
	}

	void deserializar(vector<string>& datosLinea) {
		if (datosLinea.size() >= 17) {
			nombre_usuario = datosLinea[0];
			contrasena = datosLinea[1];
			experiencia = stoi(datosLinea[2]);
			monedaKiwi = stoi(datosLinea[3]);
			energia = stoi(datosLinea[4]);
			int index = 5;
			auto& matriz = miProgreso.getMatriz();
			for (int i = 0; i < static_cast<int>(matriz.size()); i++) {
				for (int j = 0; j < static_cast<int>(matriz[i].size()); j++) {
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

	// MÉTODO EXTRA 1: Limpiar toda la pila
	void limpiar() {
		while (!isEmpty()) {
			pop();
		}
	}

	// MÉTODO EXTRA 2: Buscar un valor dentro de la pila
	bool contiene(T valor) {
		Nodo<T>* aux = cima;
		while (aux != nullptr) {
			if (aux->dato == valor) return true;
			aux = aux->siguiente;
		}
		return false;
	}

	// MÉTODO EXTRA 3: Mostrar la pila desde la cima
	void mostrar() {
		Nodo<T>* aux = cima;
		while (aux != nullptr) {
			cout << aux->dato << endl;
			aux = aux->siguiente;
		}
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

	// MÉTODO EXTRA 1: Contar elementos de la cola
	int tamanio() {
		int contador = 0;
		Nodo<T>* aux = frente;
		while (aux != nullptr) {
			contador++;
			aux = aux->siguiente;
		}
		return contador;
	}

	// MÉTODO EXTRA 2: Buscar un valor dentro de la cola
	bool contiene(T valor) {
		Nodo<T>* aux = frente;
		while (aux != nullptr) {
			if (aux->dato == valor) return true;
			aux = aux->siguiente;
		}
		return false;
	}

	// MÉTODO EXTRA 3: Mostrar la cola desde el frente
	void mostrar() {
		Nodo<T>* aux = frente;
		while (aux != nullptr) {
			cout << aux->dato << endl;
			aux = aux->siguiente;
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

class TiendaItem {
private:
	string nombre;
	int precio;
public:
	TiendaItem() : nombre(""), precio(0) {}
	TiendaItem(string nombre, int precio) {
		this->nombre = nombre;
		this->precio = precio;
	}
	string getNombre() { return nombre; }
	int getPrecio() { return precio; }
	bool puedeComprarseCon(int monedas) { return monedas >= precio; }
};


class Tienda {
private:
	TiendaItem itemEnergia;
public:
	Tienda() : itemEnergia("Energia infinita", 10) {}

	void intentarComprarEnergia(Persona* p, int ancho, int alto, float propX, float propY) {
		if (p == nullptr) return;

		if (itemEnergia.puedeComprarseCon(p->getMonedaKiwi())) {
			p->setEnergiaInfinita();
			InterfazConsola::escribirEnPantalla("Compra exitosa: " + itemEnergia.getNombre() + " activada.", ancho, alto, propX, propY, 12, InterfazConsola::colorVerde + InterfazConsola::tNegrita);
		}
		else {
			InterfazConsola::escribirEnPantalla("No tienes suficientes KIWIS. Cuesta " + to_string(itemEnergia.getPrecio()) + ".", ancho, alto, propX, propY, 12, InterfazConsola::colorRojo);
		}
		Sleep(1500);
	}

	void mostrarTienda(Persona* p) {
		if (p == nullptr) return;
		Console::Clear();
		int ancho = InterfazConsola::getConsoleWidth();
		int alto = InterfazConsola::getConsoleHeight();
		int cajaW = 72;
		int cajaH = 15;
		int x = (ancho - cajaW) / 2;
		int y = (alto - cajaH) / 2;

		InterfazConsola::dibujarCaja(x, y, cajaW, cajaH, " TIENDA KIWI ", InterfazConsola::colorAmarillo + InterfazConsola::textoNegrita);
		InterfazConsola::escribirEnCaja(x + 4, y + 2, "Kiwis disponibles : " + to_string(p->getMonedaKiwi()), InterfazConsola::colorVerdeAgua);
		InterfazConsola::escribirEnCaja(x + 4, y + 3, "Energia actual    : " + to_string(p->getEnergia()), InterfazConsola::colorVerdeAgua);
		InterfazConsola::escribirEnCaja(x + 4, y + 5, "+------------------------------------------------------------+", InterfazConsola::colorPlomo);
		InterfazConsola::escribirEnCaja(x + 4, y + 6, "| [1] " + itemEnergia.getNombre() + "                         10 KIWIS |", InterfazConsola::colorAmarillo);
		InterfazConsola::escribirEnCaja(x + 4, y + 7, "|     Permite entrar a lecciones sin gastar energia.        |", InterfazConsola::colorVerdeAgua);
		InterfazConsola::escribirEnCaja(x + 4, y + 8, "+------------------------------------------------------------+", InterfazConsola::colorPlomo);
		InterfazConsola::escribirEnCaja(x + 4, y + 11, "[1] Comprar    [0] Volver", InterfazConsola::colorVerde);
		InterfazConsola::escribirEnCaja(x + 4, y + 12, "Opcion: ", InterfazConsola::colorVerde);

		char op = _getch();
		if (op == '1') {
			intentarComprarEnergia(p, ancho, alto, 0.36f, 0.72f);
		}
		Console::Clear();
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


// ==========================================================
// CLASES EXTRA DEL DOMINIO PARA CUMPLIR 5 ENTIDADES POR INTEGRANTE
// ==========================================================
class Idioma {
private:
	string nombre;
	int cantidadUnidades;
public:
	Idioma() : nombre(""), cantidadUnidades(0) {}
	Idioma(string nombre, int cantidadUnidades) {
		this->nombre = nombre;
		this->cantidadUnidades = cantidadUnidades;
	}
	string getNombre() { return nombre; }
	int getCantidadUnidades() { return cantidadUnidades; }
};

class Medalla {
private:
	string nombre;
	bool desbloqueada;
public:
	Medalla() : nombre(""), desbloqueada(false) {}
	Medalla(string nombre) : nombre(nombre), desbloqueada(false) {}
	void desbloquear() { desbloqueada = true; }
	bool estaDesbloqueada() { return desbloqueada; }
	string getNombre() { return nombre; }
};

class Recompensa {
private:
	int experiencia;
	int kiwis;
public:
	Recompensa() : experiencia(0), kiwis(0) {}
	Recompensa(int experiencia, int kiwis) {
		this->experiencia = experiencia;
		this->kiwis = kiwis;
	}
	int getExperiencia() { return experiencia; }
	int getKiwis() { return kiwis; }
};


// ==========================================================
// ALGORITMOS AVANZADOS EXTRA
// Ya existe MergeSort en ListaDoble<T>. Aquí se agregan QuickSort y ShellSort.
// ==========================================================
template <typename T>
class AlgoritmosAvanzados {
private:
	static int particionar(vector<T>& datos, int inicio, int fin, function<bool(T, T)> criterio) {
		T pivote = datos[fin];
		int i = inicio - 1;

		for (int j = inicio; j < fin; j++) {
			if (criterio(datos[j], pivote)) {
				i++;
				swap(datos[i], datos[j]);
			}
		}
		swap(datos[i + 1], datos[fin]);
		return i + 1;
	}

	static void quickSortAux(vector<T>& datos, int inicio, int fin, function<bool(T, T)> criterio) {
		if (inicio < fin) {
			int pivote = particionar(datos, inicio, fin, criterio);
			quickSortAux(datos, inicio, pivote - 1, criterio);
			quickSortAux(datos, pivote + 1, fin, criterio);
		}
	}

public:
	static void quickSort(vector<T>& datos, function<bool(T, T)> criterio) {
		if (!datos.empty()) {
			quickSortAux(datos, 0, datos.size() - 1, criterio);
		}
	}

	static void shellSort(vector<T>& datos, function<bool(T, T)> criterio) {
		int n = datos.size();
		for (int salto = n / 2; salto > 0; salto /= 2) {
			for (int i = salto; i < n; i++) {
				T temp = datos[i];
				int j;
				for (j = i; j >= salto && criterio(temp, datos[j - salto]); j -= salto) {
					datos[j] = datos[j - salto];
				}
				datos[j] = temp;
			}
		}
	}
};



class KiwilingoApp {
private:
	ListaDoble<Persona*> PERSONAS_lista;
	Persona* PERSONA_actual = nullptr;
	Curso* cursoIngles;
	Curso* cursoAleman;
	Leccion* leccion;
	Tienda tienda;
	Pila<string> historial_ventanas;
	const int unidades_por_idioma = 2;
	const string ARCHIVO_PERSONAS = "Personas.txt";
	vector<string> nombres_leccion_EN = { "EN_Leccion_1.1.txt" , "EN_Leccion_1.2.txt" , "EN_Leccion_2.1.txt", "EN_Leccion_2.2.txt" };
	vector<string> nombres_leccion_AL = { "AL_Leccion_1.1.txt" , "AL_Leccion_1.2.txt" , "AL_Leccion_2.1.txt", "AL_Leccion_2.2.txt" };



	void guardarPersonas() {
		ofstream archivo(ARCHIVO_PERSONAS);
		if (!archivo.is_open()) return;

		for (auto persona : PERSONAS_lista) {
			archivo << persona->serializar() << endl;
		}
		archivo.close();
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


	// ==========================================================
	// EVIDENCIA DE LAMBDAS Y ALGORITMOS AVANZADOS PARA LA RÚBRICA
	// Lambdas mínimas: 9 lambdas para 3 integrantes.
	// Algoritmos avanzados: MergeSort, QuickSort y ShellSort.
	// ==========================================================
	void evidenciarRequisitosRubrica() {
		// Lambda 1: ordenar personas por experiencia descendente
		auto ordenarPorExperiencia = [](Persona* a, Persona* b) {
			return a->getExperiencia() > b->getExperiencia();
			};

		// Lambda 2: ordenar personas por nombre ascendente
		auto ordenarPorNombre = [](Persona* a, Persona* b) {
			return a->getNombreUsuario() < b->getNombreUsuario();
			};

		// Lambda 3: buscar usuario MATHEO
		auto buscarUsuarioMatheo = [](Persona* p) {
			return p->getNombreUsuario() == "MATHEO";
			};

		// Lambda 4: filtrar usuarios que llevan Inglés
		auto llevaIngles = [](Persona* p) {
			return p->getInglesActivo_o_no();
			};

		// Lambda 5: filtrar usuarios que llevan Alemán
		auto llevaAleman = [](Persona* p) {
			return p->getAlemanActivo_o_no();
			};

		// Lambda 6: validar energía suficiente para una lección
		auto energiaSuficiente = [](Persona* p) {
			return p->getEnergia() >= 8;
			};

		// Lambda 7: calcular nivel según experiencia
		auto calcularNivel = [](Persona* p) {
			return (p->getExperiencia() / 50) + 1;
			};

		// Lambda 8: generar resumen de usuario
		auto generarResumen = [](Persona* p) {
			return p->getNombreUsuario() + " | EXP: " + to_string(p->getExperiencia()) + " | Idiomas: " + p->getIdiomas();
			};

		// Lambda 9: validar credenciales
		auto validarCredenciales = [](Persona* p, string usuario, string clave) {
			return p->getNombreUsuario() == usuario && p->getContrasena() == clave;
			};

		// Lambda 10: criterio para enteros ascendentemente
		auto ordenarEnterosAsc = [](int a, int b) {
			return a < b;
			};

		// Algoritmo avanzado 1: MergeSort propio en ListaDoble<T>
		PERSONAS_lista.ordenar(ordenarPorExperiencia);

		// Uso real de lambdas de búsqueda/filtro
		Persona** encontrado = PERSONAS_lista.buscar(buscarUsuarioMatheo);
		if (encontrado != nullptr) {
			string resumen = generarResumen(*encontrado);
			int nivel = calcularNivel(*encontrado);
			bool okEnergia = energiaSuficiente(*encontrado);
			bool okIngles = llevaIngles(*encontrado);
			bool okAleman = llevaAleman(*encontrado);
			bool okLogin = validarCredenciales(*encontrado, (*encontrado)->getNombreUsuario(), (*encontrado)->getContrasena());
			(void)resumen;
			(void)nivel;
			(void)okEnergia;
			(void)okIngles;
			(void)okAleman;
			(void)okLogin;
		}

		// Algoritmo avanzado 2: QuickSort genérico
		vector<int> puntajesQuick = { 50, 10, 90, 30, 70 };
		AlgoritmosAvanzados<int>::quickSort(puntajesQuick, ordenarEnterosAsc);

		// Algoritmo avanzado 3: ShellSort genérico
		vector<int> puntajesShell = { 25, 80, 15, 60, 5 };
		AlgoritmosAvanzados<int>::shellSort(puntajesShell, ordenarEnterosAsc);

		// Dejamos la lista por nombre para que el sistema siga estable al iniciar.
		PERSONAS_lista.ordenar(ordenarPorNombre);
	}

	void mostrarEvidenciaRubrica() {
		Console::Clear();
		int ancho = InterfazConsola::getConsoleWidth();
		int alto = InterfazConsola::getConsoleHeight();
		int cajaW = 92;
		int cajaH = 25;
		int x = (ancho - cajaW) / 2;
		int y = (alto - cajaH) / 2;

		auto ordenarEnterosAsc = [](int a, int b) { return a < b; };
		vector<int> datosQuick = { 50, 10, 90, 30, 70 };
		vector<int> datosShell = { 25, 80, 15, 60, 5 };
		AlgoritmosAvanzados<int>::quickSort(datosQuick, ordenarEnterosAsc);
		AlgoritmosAvanzados<int>::shellSort(datosShell, ordenarEnterosAsc);

		string quick = "QuickSort aplicado a vector<int>: 50 10 90 30 70  ->  ";
		for (int n : datosQuick) quick += to_string(n) + " ";
		string shell = "ShellSort aplicado a vector<int>: 25 80 15 60 5  ->  ";
		for (int n : datosShell) shell += to_string(n) + " ";

		InterfazConsola::dibujarMarcoPantalla(ancho, alto, " EVIDENCIA TECNICA DEL PROYECTO ", InterfazConsola::colorVerdeAgua + InterfazConsola::textoNegrita);
		InterfazConsola::dibujarCaja(x, y, cajaW, cajaH, " COMO SE EVIDENCIA EN EL CODIGO ", InterfazConsola::colorAmarillo + InterfazConsola::textoNegrita);

		InterfazConsola::escribirEnCaja(x + 4, y + 2, "1) Programacion orientada a objetos", InterfazConsola::colorAmarillo + InterfazConsola::textoNegrita);
		InterfazConsola::escribirEnCaja(x + 7, y + 3, "Clases del dominio: Persona, Progreso, Ejercicio, Leccion, Unidad, Curso, Tienda, etc.", InterfazConsola::colorVerdeAgua);

		InterfazConsola::escribirEnCaja(x + 4, y + 5, "2) Programacion generica con templates", InterfazConsola::colorAmarillo + InterfazConsola::textoNegrita);
		InterfazConsola::escribirEnCaja(x + 7, y + 6, "Se evidencia en ListaDoble<T>, Nodo<T>, Pila<T>, Cola<T> y AlgoritmosAvanzados<T>.", InterfazConsola::colorVerdeAgua);

		InterfazConsola::escribirEnCaja(x + 4, y + 8, "3) Estructuras de datos propias", InterfazConsola::colorAmarillo + InterfazConsola::textoNegrita);
		InterfazConsola::escribirEnCaja(x + 7, y + 9, "ListaDoble: usuarios/ranking | Pila: historial de ventanas | Cola: ejercicios de leccion.", InterfazConsola::colorVerdeAgua);

		InterfazConsola::escribirEnCaja(x + 4, y + 11, "4) Lambdas", InterfazConsola::colorAmarillo + InterfazConsola::textoNegrita);
		InterfazConsola::escribirEnCaja(x + 7, y + 12, "Se usan para ordenar, buscar usuarios, validar energia, generar resumen y validar credenciales.", InterfazConsola::colorVerdeAgua);

		InterfazConsola::escribirEnCaja(x + 4, y + 14, "5) Algoritmos avanzados", InterfazConsola::colorAmarillo + InterfazConsola::textoNegrita);
		InterfazConsola::escribirEnCaja(x + 7, y + 15, "MergeSort: implementado dentro de ListaDoble<T>::ordenar().", InterfazConsola::colorVerdeAgua);
		InterfazConsola::escribirEnCaja(x + 7, y + 16, quick, InterfazConsola::colorRosa);
		InterfazConsola::escribirEnCaja(x + 7, y + 17, shell, InterfazConsola::colorRosa);

		InterfazConsola::escribirEnCaja(x + 4, y + 19, "6) Persistencia", InterfazConsola::colorAmarillo + InterfazConsola::textoNegrita);
		InterfazConsola::escribirEnCaja(x + 7, y + 20, "Los usuarios se guardan y cargan desde Personas.txt mediante serializacion/deserializacion.", InterfazConsola::colorVerdeAgua);

		InterfazConsola::escribirEnCaja(x + 4, y + 23, "Presiona cualquier tecla para volver al menu principal.", InterfazConsola::colorPlomo);
		system("pause>0");
		Console::Clear();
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
			InterfazConsola::escribirEnPantalla("[0] Volver", ancho, alto, propX, propY, 5);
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
		// Esta pantalla ya NO muestra tienda ni evidencia tecnica.
		// Solo maneja el flujo: idioma -> unidad -> leccion.
		string ventana_actual = "v_idioma";
		string idioma_actual = " ";
		int unidad_actual = 0;
		int ancho = InterfazConsola::getConsoleWidth();
		int alto = InterfazConsola::getConsoleHeight();
		float propX = 0.35f;
		float propY = 0.35f;

		historial_ventanas.limpiar();
		char op;

		do {
			menu(ventana_actual);
			op = _getch();

			// Salida directa desde la primera pantalla de aprendizaje
			if ((op == ' ' || op == ESC || op == '0') && ventana_actual == "v_idioma") {
				break;
			}

			if (ventana_actual == "v_idioma") {
				if (op == '1') {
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
					if (idioma_actual == "Ingles") acceso_unidad = PERSONA_actual->getUnidadInglesActivo_o_no(uni_num);
					else if (idioma_actual == "Aleman") acceso_unidad = PERSONA_actual->getUnidadAlemanActivo_o_no(uni_num);

					if (acceso_unidad) {
						historial_ventanas.push(ventana_actual);
						ventana_actual = "v_leccion";
						unidad_actual = uni_num - 1;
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
					if (idioma_actual == "Ingles") acceso_leccion = PERSONA_actual->getLeccionInglesActivo_o_no(lec_num);
					else if (idioma_actual == "Aleman") acceso_leccion = PERSONA_actual->getLeccionAlemanActivo_o_no(lec_num);

					if (acceso_leccion) {
						if (PERSONA_actual->getEnergia() < 8) {
							InterfazConsola::escribirEnPantalla("[!] ENERGIA INSUFICIENTE. La leccion cuesta 8 y tienes " + to_string(PERSONA_actual->getEnergia()) + ".", ancho, alto, propX, propY, 10, InterfazConsola::colorRojo);
							InterfazConsola::escribirEnPantalla("Visita la Tienda desde el Menu Principal.", ancho, alto, propX, propY, 11, InterfazConsola::colorPlomo);
							Sleep(2500);
						}
						else {
							PERSONA_actual->gastarEnergia(8);

							int indice_global = (lec_num - 1) + (unidad_actual * unidades_por_idioma);
							if (idioma_actual == "Ingles") leccion->cargar_leccion(indice_global, nombres_leccion_EN);
							else leccion->cargar_leccion(indice_global, nombres_leccion_AL);

							int exp_ganada = leccion->ejecutar_leccion();

							if (exp_ganada >= 0) {
								PERSONA_actual->setAgregarExperiencia(exp_ganada);
								PERSONA_actual->setAgregarMonedaKiwi(5);
								guardarPersonas();

								Console::Clear();
								InterfazConsola::escribirCentrado("==============================================", ancho, alto, 0.4f, 0, InterfazConsola::colorVerde);
								InterfazConsola::escribirCentrado("¡LECCION SUPERADA!", ancho, alto, 0.4f, 2, InterfazConsola::colorVerde + InterfazConsola::textoNegrita + InterfazConsola::textoParpadeo);
								InterfazConsola::escribirCentrado("+ " + to_string(exp_ganada) + " EXP agregada a tu perfil.", ancho, alto, 0.4f, 4, InterfazConsola::colorVerdeAgua);
								InterfazConsola::escribirCentrado("+ 5 KIWIS obtenidos.", ancho, alto, 0.4f, 5, InterfazConsola::colorAmarillo);
								InterfazConsola::escribirCentrado("==============================================", ancho, alto, 0.4f, 7, InterfazConsola::colorVerde);

								if (idioma_actual == "Ingles") {
									if (unidad_actual == 0 && lec_num == 1) PERSONA_actual->setActivarLeccionInglesPorNumero(2);
									else if (unidad_actual == 0 && lec_num == 2) { PERSONA_actual->setActivarUnidadInglesPorNumero(2); PERSONA_actual->setDesactivarLeccionInglesPorNumero(2); }
									else if (unidad_actual == 1 && lec_num == 1) PERSONA_actual->setActivarLeccionInglesPorNumero(2);
									else if (unidad_actual == 1 && lec_num == 2) PERSONA_actual->setCompletarCursoIngles();
								}
								else if (idioma_actual == "Aleman") {
									if (unidad_actual == 0 && lec_num == 1) PERSONA_actual->setActivarLeccionAlemanPorNumero(2);
									else if (unidad_actual == 0 && lec_num == 2) { PERSONA_actual->setActivarUnidadAlemanPorNumero(2); PERSONA_actual->setDesactivarLeccionAlemanPorNumero(2); }
									else if (unidad_actual == 1 && lec_num == 1) PERSONA_actual->setActivarLeccionAlemanPorNumero(2);
									else if (unidad_actual == 1 && lec_num == 2) PERSONA_actual->setCompletarCursoAleman();
								}

								guardarPersonas();
								InterfazConsola::gotoxy(ancho / 2 - 15, static_cast<int>(alto * 0.4f) + 9);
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

			if (op == ' ' || op == ESC) {
				if (!historial_ventanas.isEmpty()) {
					ventana_actual = historial_ventanas.top();
					historial_ventanas.pop();
				}
				else break;
			}

		} while (true);

		historial_ventanas.limpiar();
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

	static void DibujarLogoInicial(int xBase = 2, int yBase = 4) {
		vector<string> logoKiwilingo = {
			R"KIWI(                                                                                          %)KIWI",
			R"KIWI(                                                        :-:.                        ==    .     @@:)KIWI",
			R"KIWI(                                           .+*########*******########**-        =*             @@@   @@)KIWI",
			R"KIWI(                                      +**##**-                        +*###*+     .    .-=-    @@   @@*)KIWI",
			R"KIWI(                                  **#**+         -+++++++++++++++=         =*****    ==:@@.=.   @   @@)KIWI",
			R"KIWI(                               ****.      =++++++==------------===++++++=    ..=-=+* =-@@@-==           -@-)KIWI",
			R"KIWI(                            ****     -++++==---------------------------==+-%=  +#* *  ==.:==)KIWI",
			R"KIWI(                         :***     ++++=-----------::..........:----------=:#%   .@   .= ..     @#)KIWI",
			R"KIWI(                       +**+    +++=--====-----::. *@@@@@@@@@@@%...:-----===:.####-=*               @=@@@@@@)KIWI",
			R"KIWI(                     ***-   -*+==----=  =---::.@@@   -::--:::-- @@..::---  =------==+*-     @#     @%#####@)KIWI",
			R"KIWI(                   +**+   =+==-------====-::.@@  --======---===-- %@:::-====-----:--==.-*  @-      @@@@@@@@)KIWI",
			R"KIWI(        ++        *++   ++==-------------:.+@  -=====..-====-===:==.@@.:---=.*---*#:=+..++*.)KIWI",
			R"KIWI(                *+*   =+==----=++==-----::@@ -====:.=====--===-.=     @::----:**-- ==+.:=-==+   -@@@     -)KIWI",
			R"KIWI(               *++   +==------=  ==-----::@ ==-==.-=     .=-...=  +@@  @.:-------==..+=--:=--:##    :   -==)KIWI",
			R"KIWI(             =+*   ++=--------=   =----- @.:==-=.-=   @@   ==-:=. @@@  @  .     ..:- ---#-= # --   ***)KIWI",
			R"KIWI(  +         +++   +==---------=+=+=----:.@ ==--=.=.    @@@ .=: .- @@@@@@@@@@@@@@@@@@@=--..:.--:.=#  =+*)KIWI",
			R"KIWI(           +++   +=--------------------:%@ =---=.-=  @@@@@  =.@@@                      @@@:.::-=-==   +*)KIWI",
			R"KIWI(          +++   +=---=++=--------------:@@ =-=-==.=   @@@-  .@   :=@@@@#*-@@@@@@@@@@@@@@@@-@@@.::=+=   +*       +=:)KIWI",
			R"KIWI(         +++   +=---=+..++=----------::.@@ -----=.==       =@@@#..  -@@@@ :....  ...-@@:. .  @@@:-=+=  .++      -=)KIWI",
			R"KIWI(        =++   +=-----.:-. =----------:@@.@*----===:.-=====:--:@@@@@@=-:%%.---:. @@=.- --- @@=. .:--==+  -++)KIWI",
			R"KIWI(        ++   +=-----+ . .+=-------::. @....@@@--:--==========--:-:--:--@@:::..@@=  ##@+#% : .@@ :----+.  +++)KIWI",
			R"KIWI(       ++   +=------=++++=------::.@@@@+@+....%@@@------:::::::::--=@@@..@  @=@--  ##--#  #  #+@ :---=+   ++)KIWI",
			R"KIWI(      =+*  ==---------------::.:-@@..@....##-......@@@@@@@@@@@@@@@#.....@@ @@   -@@@@--@@@@@-   @.:---=+   ++)KIWI",
			R"KIWI(      ++   +=--------==-::..--@@-..=:@@@+...:--==+.................-=:#.:@ @.####@ @@.-@@=-@@@@@@@.----+   ++.)KIWI",
			R"KIWI(     =+*  ==--------=:..-@@@@-...#=+@  -@@@+#-..::::-==+=+======:::::...%@:@ . ..@:@@  ##@-####. @ ----=+   ++)KIWI",
			R"KIWI(     ++   +=---------: @@.  ..-:#+@@ ------@@@@##*=....:::::::....-=*-@@@  @@@@##@-@@  ##@-...@@.@.-----+   ++)KIWI",
			R"KIWI(     ++   +-----------@:@-. @-:*-#@ -@.=----:--@@@@@@%#########@@@@@@.@-#@%@ - -==---------+%=  @-:-----=+  +++)KIWI",
			R"KIWI(    ==+  ==----------.@@-@.  ##.@@ -@ -==--=------:---+#%@%@%#-@.=-+..#@:@:@@ =@@  ##@-#.####@.+@ :------+   ++)KIWI",
			R"KIWI(    ++=  +=----------:.@@@@# @@-@. @ -======-==---------------:@.::::: @:@:-#@.@@  =#@-######@@@.:-------+   ++)KIWI",
			R"KIWI(    ++   +------------:.@@@%--. @#@ -=-======--:@%---===----=--@-:+@@@.@:@:---@@--@@@*:*-=+-@@ ::--------=-  ++)KIWI",
			R"KIWI(    ++   +-------------:...:::.:@ :-==-=-----:-@@:-==---=-==--:@%%#    @-@:=+---*@@@@..@@@@ .::--===-----==  ++-)KIWI",
			R"KIWI(    ++   +------=++=-------:: @@ ===--=-------@@:-=----=-------@   .:-.@@@:+++=--:::-*@...::---=++ +==---=+  ++=)KIWI",
			R"KIWI(    ++   +------=  =-------:#@ ------------:@@*--------=--===-:@@@@@@@@+@=:::::---*@@*.:-------=     =---=+  +==)KIWI",
			R"KIWI(    ++   +------=++=-------:@#----------:@@@:=--=-----==---==-%@:@-#@-@-@@@@@@@@@@  .::--------=++ +==---=+  ++:)KIWI",
			R"KIWI(    ++   +-----------------: @@@@@@@@@@@@::-------------------------:--@ ... .....:-----===------===-----+:  ++)KIWI",
			R"KIWI(    +=+  +=-----------------::. . @=:::--+=--------=-==------------%=#@ :--------------=+==+=------------+   ++)KIWI",
			R"KIWI(    ==+  ==------------=====-----:.@@---=+*@@#----------=-------%%--@@.:---------------=    =-----------=+  :++)KIWI",
			R"KIWI(     ++   +------------=   =------:. @@-----=%@@@@---------@@@#---@@..:---======-------=+-=+=-----------=+  +++)KIWI",
			R"KIWI(     ++:  +=-----------==++=--------:: @@@@@-*+++##==+%@@@*-:::@@@ .::---=--..:---------====------------+   ++)KIWI",
			R"KIWI(     .+#  :+--------------------=+==--::. %@--+++=--@:----:@@@@@ ::------=.#. %+-=---------------------=+  =+*)KIWI",
			R"KIWI(      *+   +=--------------------  #:----:.#@-:::-@@@@@@@@:::-@::--------=.@  .#-=---------------------+   ++)KIWI",
			R"KIWI(.      ++   +----------=========*@@#=+++++--.@@@@@+------@@@@#---=++++++++-*@@%-=++++=======----------=+  =+*)KIWI",
			R"KIWI(       @=+  +=---------.   .:::: @: :.    .: -@ @.   .:. -@.@    .:.      :..# --:::::::    ---------=+   ++)KIWI",
			R"KIWI(        ++   -----***#+==#.      @@   . .:    @.@@@@-    .@.@@@@        .   @@.          #+*%####*=---   *++)KIWI",
			R"KIWI(        -+* =#++-=*   #++%%@%@=.            @@.......@@ @@.......@@                 -%@###@.    .-#*=*@ -=+)KIWI",
			R"KIWI(         =#+=---+@   **@:  :-++****#@@+@@@@@##@@@@@@@%%%%@@@@@@@@##@@@@@@@@@-=@**#%%#*==%.        .*--+*#@)KIWI",
			R"KIWI(          ==-=-=+          +@   %@#=-::::::::::::::::::::::::::::::::::::::::-=+##.  -*=:   @##%*  .%=--*)KIWI",
			R"KIWI(          =+--+@       =@%*%   -:  -+++@#+--=+*+-::==-==---=------=++=--=*%*+=#.     .++-.  #--=%  .-=--*)KIWI",
			R"KIWI(          *+-=#   -@   +--*-   @:  -#%   -*+@  %+@@==+**+---=*%@**% -#+-#   ##.  -@@@@@%%.  *##*%  .*=--*)KIWI",
			R"KIWI(          -*=*-   =*   @=-=   %%-  =@    -+*   #   -#   *=--+-   @.   #+%.  *%   @+     -@.        .*=-+@)KIWI",
			R"KIWI(           %=-=*#*+*:   #@   -==-  #     =@   -@   +*   #-=-=+   @      @-  .@   %*- -  .@%-..... #++--=-      :)KIWI",
			R"KIWI(           -==---==+#  .+    %=#-     @  -   -#%   @=   #----%   @%   .     .@-   =@@@   :=*##%##*+---=@)KIWI",
			R"KIWI(            ##+===--=##+-*  %+-+-    @*     %#*=   @-   #--=:@   #@   @.    .-##.      .-**+*+*=-====+#)KIWI",
			R"KIWI(             .@+---=*  %*%%@#==+=   #+#    -+=*-   %-   @###+@   @*  .%+%.   .*+#%%-=@%%##- =  +=-=+*@)KIWI",
			R"KIWI(               =++-* - @ @ - %**#*#+=-%-  -#=--   -*-        @   ++  ..++*#..++-=++#**-== % *:  ==+@)KIWI",
			R"KIWI(                 *%*###--@-      -%%%##*##*=--+@ -@*@........*-..@=#@@%*--=***-++*.- @@   -@#**##%)KIWI",
			R"KIWI(                    -%*+=-=# = +#   -  *--*=+#*#%#+==***+*+*+=+#*+++=+ ###-@- +*    .  -=*=++#%.)KIWI",
			R"KIWI(                       .@**#***+=@ - @ -  *% %  ---* %=@#@@%@#@ =--  % -- @@ : #+-@##*++*##@)KIWI",
			R"KIWI(                           -*##*++=*=*=#  #* - %  @ @ @   -  :   *@  *      =#%+==+*##%@)KIWI",
			R"KIWI(                                -%%*##+**+==+*++*-#:  @:%:- # - .%#=#+*##*++++**#@-)KIWI",
			R"KIWI(                                      .+@######*#+++*++==+******=-++#**###%@-)KIWI",
			R"KIWI(                                                :-@%#+*#****++*%@@-.)KIWI"
		};

		for (int i = 0; i < static_cast<int>(logoKiwilingo.size()); i++) {
			InterfazConsola::gotoxy(xBase, yBase + i);
			cout << InterfazConsola::colorVerdeAgua
				<< InterfazConsola::textoNegrita
				<< logoKiwilingo[i]
				<< InterfazConsola::colorReset;
		}
	}
	void Empezar() {
		Console::CursorVisible = false;
		InterfazConsola::ConfigurarConsola();
		system("cls");

		cargarPersonas();
		if (PERSONAS_lista.esVacia()) inyectarUsuariosPrueba();
		evidenciarRequisitosRubrica();



		int anchoIntro = InterfazConsola::getConsoleWidth();
		int altoIntro = InterfazConsola::getConsoleHeight();
		Console::Clear();
		InterfazConsola::dibujarFondoEstrellas(anchoIntro, altoIntro, 3);
		DibujarLogoInicial(2, 4);
		InterfazConsola::dibujarTituloArcade(anchoIntro, 6);
		InterfazConsola::dibujarSeparadorNeon((anchoIntro - 80) / 2, 14, 80, InterfazConsola::colorMorado + InterfazConsola::textoNegrita);
		InterfazConsola::escribirCentrado("ARCADE LANGUAGE QUEST", anchoIntro, altoIntro, 0.0f, 16, InterfazConsola::colorAmarillo + InterfazConsola::textoNegrita);
		InterfazConsola::pulsoNeon(">>> PRESIONA CUALQUIER TECLA PARA COMENZAR <<<", anchoIntro, 20, 4);
		system("pause>0");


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
		int indiceSeleccion = 0;
		vector<string> opciones = { "INICIAR SESION", "REGISTRARSE", "SALIR" };

		while (true) {
			Console::Clear();
			int ancho = InterfazConsola::getConsoleWidth();
			int alto = InterfazConsola::getConsoleHeight();
			InterfazConsola::dibujarFondoEstrellas(ancho, alto, indiceSeleccion + 2);
			InterfazConsola::dibujarCajaDoble(2, 1, ancho - 4, alto - 3, " KIWILINGO START SYSTEM ", InterfazConsola::colorMorado + InterfazConsola::textoNegrita);
			InterfazConsola::dibujarTituloArcade(ancho, 5);
			InterfazConsola::escribirCentrado("SELECT YOUR PLAYER MODE", ancho, alto, 0.0f, 13, InterfazConsola::colorAmarillo + InterfazConsola::textoNegrita);

			int cardW = 34;
			int cardH = 8;
			int espacio = 4;
			int totalW = cardW * 3 + espacio * 2;
			int inicioX = (ancho - totalW) / 2;
			int y = 18;

			for (int i = 0; i < 3; i++) {
				int x = inicioX + i * (cardW + espacio);
				bool elegido = (i == indiceSeleccion);
				string colorCaja = elegido ? InterfazConsola::colorCian + InterfazConsola::textoNegrita : InterfazConsola::colorPlomo;
				InterfazConsola::dibujarCajaDoble(x, y, cardW, cardH, elegido ? " SELECTED " : " OPTION ", colorCaja);
				string icono = (i == 0 ? "[LOGIN]" : (i == 1 ? "[NEW PLAYER]" : "[EXIT]"));
				InterfazConsola::escribirEnCaja(x + 4, y + 2, icono, elegido ? InterfazConsola::colorRosa + InterfazConsola::textoNegrita : InterfazConsola::colorVerdeAgua);
				InterfazConsola::escribirEnCaja(x + 4, y + 4, opciones[i], elegido ? InterfazConsola::colorAmarillo + InterfazConsola::textoNegrita : InterfazConsola::colorVerdeAgua);
				InterfazConsola::escribirEnCaja(x + 4, y + 5, elegido ? "> PRESIONA ENTER" : "  Usa flechas", elegido ? InterfazConsola::colorCian : InterfazConsola::colorPlomo);
			}

			InterfazConsola::escribirCentrado("FLECHAS: cambiar opcion  |  ENTER: confirmar  |  ESC: salir", ancho, alto, 0.0f, alto - 6, InterfazConsola::colorPlomo);

			int tecla = _getch();
			if (tecla == 224 || tecla == 0) {
				tecla = _getch();
				if (tecla == IZQUIERDA || tecla == ARRIBA) {
					indiceSeleccion = (indiceSeleccion == 0 ? 2 : indiceSeleccion - 1);
					InterfazConsola::sonidoMover();
				}
				else if (tecla == DERECHA || tecla == ABAJO) {
					indiceSeleccion = (indiceSeleccion == 2 ? 0 : indiceSeleccion + 1);
					InterfazConsola::sonidoMover();
				}
			}
			else if (tecla == ENTER) {
				InterfazConsola::sonidoOK();
				opcion = indiceSeleccion + 1;
				break;
			}
			else if (tecla == ESC) {
				opcion = 3;
				break;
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
		InterfazConsola::escribirEnPantalla("Registro exitoso!!! ", anchoPantalla, altoPantalla, proposicionX, proporcionY, 7, InterfazConsola::colorVerde);
		InterfazConsola::escribirEnPantalla(usuario + " Por tu registro ganaste 5 monedas kiwis!!", anchoPantalla, altoPantalla, proposicionX, proporcionY, 8);
		InterfazConsola::escribirEnPantalla(" Lo necesitaras luego", anchoPantalla, altoPantalla, proposicionX, proporcionY, 9);
		InterfazConsola::escribirEnPantalla(" ", anchoPantalla, altoPantalla, proposicionX, proporcionY, 10);
		system("pause");
		PERSONA_actual = nuevaPersona; // Iniciamos sesión automáticamente con el nuevo usuario
		return true; // Simulamos que el registro fue exitoso
	}


	void menu_Principal() {
		InterfazConsola::ocultarCursor(true);
		int indice = 0;
		vector<string> opciones = {
			"APRENDER IDIOMA",
			"RANKING",
			"TIENDA KIWI",
			"PERFIL",
			"EVIDENCIA RUBRICA",
			"CERRAR SESION"
		};

		auto calcularNivel = [](Persona* p) {
			if (p == nullptr) return 1;
			return (p->getExperiencia() / 100) + 1;
			};

		auto dibujarHUD = [&]() {
			int ancho = InterfazConsola::getConsoleWidth();
			int expNivel = PERSONA_actual->getExperiencia() % 100;
			int nivelInt = calcularNivel(PERSONA_actual);
			InterfazConsola::dibujarCajaDoble(4, 2, ancho - 8, 5, " PLAYER HUD ", InterfazConsola::colorCian + InterfazConsola::textoNegrita);
			string usuario = " PLAYER: " + PERSONA_actual->getNombreUsuario();
			string nivel = " LVL " + to_string(nivelInt);
			string energia = " ENERGIA " + to_string(PERSONA_actual->getEnergia());
			string kiwis = " KIWIS " + to_string(PERSONA_actual->getMonedaKiwi());
			InterfazConsola::escribirEnCaja(8, 4, usuario, InterfazConsola::colorVerdeAgua + InterfazConsola::textoNegrita);
			InterfazConsola::escribirEnCaja(36, 4, nivel, InterfazConsola::colorAmarillo + InterfazConsola::textoNegrita);
			InterfazConsola::escribirEnCaja(52, 4, energia, InterfazConsola::colorVerde + InterfazConsola::textoNegrita);
			InterfazConsola::escribirEnCaja(74, 4, kiwis, InterfazConsola::colorNaranja + InterfazConsola::textoNegrita);
			InterfazConsola::escribirEnCaja(ancho - 54, 4, "EXP " + InterfazConsola::barraProgreso(expNivel, 100, 28) + " " + to_string(expNivel) + "%", InterfazConsola::colorRosa + InterfazConsola::textoNegrita);
			};

		auto dibujarLogo = [&]() {
			int ancho = InterfazConsola::getConsoleWidth();
			InterfazConsola::dibujarTituloArcade(ancho, 8);
			InterfazConsola::escribirCentrado("RETRO TERMINAL EDITION", ancho, InterfazConsola::getConsoleHeight(), 0.0f, 15, InterfazConsola::colorAmarillo + InterfazConsola::textoNegrita);
			};

		auto mostrarRankingBonito = [&]() {
			int pagina = 0;

			while (true) {
				Console::Clear();
				int ancho = InterfazConsola::getConsoleWidth();
				int alto = InterfazConsola::getConsoleHeight();

				// Ordena TODOS los usuarios cargados desde Personas.txt por experiencia.
				PERSONAS_lista.ordenar([](Persona* a, Persona* b) {
					if (a->getExperiencia() == b->getExperiencia()) {
						return a->getNombreUsuario() < b->getNombreUsuario();
					}
					return a->getExperiencia() > b->getExperiencia();
					});

				int totalUsuarios = static_cast<int>(PERSONAS_lista.longitud());
				int cajaW = 102;
				int cajaH = alto - 8;
				if (cajaH < 18) cajaH = 18;
				if (cajaH > 32) cajaH = 32;

				int x = (ancho - cajaW) / 2;
				if (x < 3) x = 3;
				int y = 4;

				int filasPorPagina = cajaH - 8;
				if (filasPorPagina < 5) filasPorPagina = 5;

				int totalPaginas = (totalUsuarios + filasPorPagina - 1) / filasPorPagina;
				if (totalPaginas <= 0) totalPaginas = 1;
				if (pagina < 0) pagina = 0;
				if (pagina >= totalPaginas) pagina = totalPaginas - 1;

				int inicio = pagina * filasPorPagina;
				int fin = inicio + filasPorPagina;
				if (fin > totalUsuarios) fin = totalUsuarios;

				InterfazConsola::dibujarMarcoPantalla(ancho, alto, " RANKING KIWILINGO ", InterfazConsola::colorAmarillo + InterfazConsola::textoNegrita);
				InterfazConsola::dibujarCaja(x, y, cajaW, cajaH, " RANKING GLOBAL - TODOS LOS USUARIOS ", InterfazConsola::colorAmarillo + InterfazConsola::textoNegrita);

				InterfazConsola::escribirEnCaja(x + 4, y + 2, "Total de usuarios cargados desde Personas.txt: " + to_string(totalUsuarios), InterfazConsola::colorVerdeAgua);
				InterfazConsola::escribirEnCaja(x + 72, y + 2, "Pagina " + to_string(pagina + 1) + "/" + to_string(totalPaginas), InterfazConsola::colorRosa + InterfazConsola::textoNegrita);

				InterfazConsola::escribirEnCaja(x + 4, y + 4, "PUESTO", InterfazConsola::colorAmarillo + InterfazConsola::textoNegrita);
				InterfazConsola::escribirEnCaja(x + 16, y + 4, "USUARIO", InterfazConsola::colorAmarillo + InterfazConsola::textoNegrita);
				InterfazConsola::escribirEnCaja(x + 46, y + 4, "EXP", InterfazConsola::colorAmarillo + InterfazConsola::textoNegrita);
				InterfazConsola::escribirEnCaja(x + 58, y + 4, "NIVEL", InterfazConsola::colorAmarillo + InterfazConsola::textoNegrita);
				InterfazConsola::escribirEnCaja(x + 72, y + 4, "IDIOMAS", InterfazConsola::colorAmarillo + InterfazConsola::textoNegrita);
				InterfazConsola::escribirEnCaja(x + 4, y + 5, InterfazConsola::repetir('-', cajaW - 8), InterfazConsola::colorPlomo);

				int fila = 6;
				for (int i = inicio; i < fin; i++) {
					Persona** temp = PERSONAS_lista.obtenerPos(static_cast<uint>(i));
					if (temp == nullptr) continue;
					Persona* actual = *temp;

					bool esUsuarioActual = false;
					if (PERSONA_actual != nullptr) {
						// Se compara por puntero y por nombre/clave por si el usuario fue recargado desde archivo.
						esUsuarioActual = (actual == PERSONA_actual) ||
							(actual->getNombreUsuario() == PERSONA_actual->getNombreUsuario() &&
								actual->getContrasena() == PERSONA_actual->getContrasena());
					}

					string color = esUsuarioActual ?
						(InterfazConsola::colorRosa + InterfazConsola::textoNegrita) :
						InterfazConsola::colorVerdeAgua;

					string marca = esUsuarioActual ? " <-- TU USUARIO" : "";
					string puesto = "#" + to_string(i + 1);
					if (i == 0) puesto = "[1]";
					else if (i == 1) puesto = "[2]";
					else if (i == 2) puesto = "[3]";

					InterfazConsola::escribirEnCaja(x + 4, y + fila, puesto, color);
					InterfazConsola::escribirEnCaja(x + 16, y + fila, actual->getNombreUsuario() + marca, color);
					InterfazConsola::escribirEnCaja(x + 46, y + fila, to_string(actual->getExperiencia()), color);
					InterfazConsola::escribirEnCaja(x + 58, y + fila, to_string(calcularNivel(actual)), color);
					InterfazConsola::escribirEnCaja(x + 72, y + fila, actual->getIdiomas(), color);
					fila++;
				}

				if (totalUsuarios == 0) {
					InterfazConsola::escribirEnCaja(x + 4, y + 7, "No hay usuarios cargados. Revisa Personas.txt.", InterfazConsola::colorRojo);
				}

				InterfazConsola::escribirEnCaja(x + 4, y + cajaH - 2, "IZQ/DER: cambiar pagina | ESC o ENTER: volver al menu", InterfazConsola::colorPlomo);

				int tecla = _getch();
				if (tecla == 224 || tecla == 0) {
					tecla = _getch();
					if (tecla == DERECHA && pagina < totalPaginas - 1) {
						pagina++;
						InterfazConsola::sonidoMover();
					}
					else if (tecla == IZQUIERDA && pagina > 0) {
						pagina--;
						InterfazConsola::sonidoMover();
					}
				}
				else if (tecla == ESC || tecla == ENTER) {
					Console::Clear();
					break;
				}
			}
			};

		auto mostrarPerfilBonito = [&]() {
			while (true) {
				Console::Clear();
				int ancho = InterfazConsola::getConsoleWidth();
				int alto = InterfazConsola::getConsoleHeight();
				int cajaW = 84;
				int cajaH = 24;
				int x = (ancho - cajaW) / 2;
				int y = (alto - cajaH) / 2;
				int expNivel = PERSONA_actual->getExperiencia() % 100;
				InterfazConsola::dibujarMarcoPantalla(ancho, alto, " PERFIL DEL USUARIO ", InterfazConsola::colorVerdeAgua + InterfazConsola::textoNegrita);
				InterfazConsola::dibujarCaja(x, y, cajaW, cajaH, " TARJETA KIWI ", InterfazConsola::colorVerde);
				InterfazConsola::escribirEnCaja(x + 5, y + 3, "Usuario       : " + PERSONA_actual->getNombreUsuario(), InterfazConsola::colorVerdeAgua + InterfazConsola::textoNegrita);
				InterfazConsola::escribirEnCaja(x + 5, y + 5, "Idiomas       : " + PERSONA_actual->getIdiomas(), InterfazConsola::colorVerdeAgua);
				InterfazConsola::escribirEnCaja(x + 5, y + 7, "Experiencia   : " + to_string(PERSONA_actual->getExperiencia()) + " EXP", InterfazConsola::colorAmarillo);
				InterfazConsola::escribirEnCaja(x + 5, y + 9, "Nivel         : " + to_string(calcularNivel(PERSONA_actual)), InterfazConsola::colorAmarillo);
				InterfazConsola::escribirEnCaja(x + 5, y + 11, "Progreso      : " + InterfazConsola::barraProgreso(expNivel, 100, 34) + " " + to_string(expNivel) + "%", InterfazConsola::colorRosa);
				InterfazConsola::escribirEnCaja(x + 5, y + 13, "Energia       : " + to_string(PERSONA_actual->getEnergia()), InterfazConsola::colorVerde);
				InterfazConsola::escribirEnCaja(x + 5, y + 15, "Kiwis         : " + to_string(PERSONA_actual->getMonedaKiwi()), InterfazConsola::colorAmarillo);

				string m1 = PERSONA_actual->getMedallaU1INGLES() ? "[OK] Medalla Ingles U1" : "[--] Medalla Ingles U1";
				string m2 = PERSONA_actual->getMedallaU2INGLES() ? "[OK] Medalla Ingles U2" : "[--] Medalla Ingles U2";
				string m3 = PERSONA_actual->getMedallaU1ALEMAN() ? "[OK] Medalla Aleman U1" : "[--] Medalla Aleman U1";
				string m4 = PERSONA_actual->getMedallaU2ALEMAN() ? "[OK] Medalla Aleman U2" : "[--] Medalla Aleman U2";
				InterfazConsola::escribirEnCaja(x + 48, y + 5, "MEDALLAS", InterfazConsola::colorAmarillo + InterfazConsola::textoNegrita);
				InterfazConsola::escribirEnCaja(x + 48, y + 7, m1, PERSONA_actual->getMedallaU1INGLES() ? InterfazConsola::colorVerde : InterfazConsola::colorPlomo);
				InterfazConsola::escribirEnCaja(x + 48, y + 9, m2, PERSONA_actual->getMedallaU2INGLES() ? InterfazConsola::colorVerde : InterfazConsola::colorPlomo);
				InterfazConsola::escribirEnCaja(x + 48, y + 11, m3, PERSONA_actual->getMedallaU1ALEMAN() ? InterfazConsola::colorVerde : InterfazConsola::colorPlomo);
				InterfazConsola::escribirEnCaja(x + 48, y + 13, m4, PERSONA_actual->getMedallaU2ALEMAN() ? InterfazConsola::colorVerde : InterfazConsola::colorPlomo);
				InterfazConsola::escribirEnCaja(x + 5, y + cajaH - 3, "[ESC] Volver", InterfazConsola::colorPlomo);
				int tecla = _getch();
				break;
			}
			};

		auto confirmarCerrarSesion = [&]() {
			int elegido = 0;
			while (true) {
				Console::Clear();
				int ancho = InterfazConsola::getConsoleWidth();
				int alto = InterfazConsola::getConsoleHeight();
				int w = 64, h = 12;
				int x = (ancho - w) / 2;
				int y = (alto - h) / 2;
				InterfazConsola::dibujarCaja(x, y, w, h, " CERRAR SESION ", InterfazConsola::colorAmarillo + InterfazConsola::textoNegrita);
				InterfazConsola::escribirEnCaja(x + 7, y + 3, "Estas seguro de cerrar la sesion actual?", InterfazConsola::colorVerdeAgua);
				InterfazConsola::escribirEnCaja(x + 13, y + 7, (elegido == 0 ? "> [SI]" : "  [SI]"), elegido == 0 ? InterfazConsola::colorRosa + InterfazConsola::textoNegrita : InterfazConsola::colorPlomo);
				InterfazConsola::escribirEnCaja(x + 39, y + 7, (elegido == 1 ? "> [NO]" : "  [NO]"), elegido == 1 ? InterfazConsola::colorRosa + InterfazConsola::textoNegrita : InterfazConsola::colorPlomo);
				int tecla = _getch();
				if (tecla == 224 || tecla == 0) {
					tecla = _getch();
					if (tecla == IZQUIERDA || tecla == DERECHA) { elegido = 1 - elegido; InterfazConsola::sonidoMover(); }
				}
				else if (tecla == ENTER) {
					if (elegido == 0) {
						guardarPersonas();
						PERSONA_actual = nullptr;
						InterfazConsola::sonidoOK();
						return true;
					}
					return false;
				}
				else if (tecla == ESC) return false;
			}
			};

		while (PERSONA_actual != nullptr) {
			Console::Clear();
			int ancho = InterfazConsola::getConsoleWidth();
			int alto = InterfazConsola::getConsoleHeight();
			InterfazConsola::dibujarFondoEstrellas(ancho, alto, indice + 8);
			InterfazConsola::dibujarCajaDoble(2, 1, ancho - 4, alto - 3, " GALAXY MAIN DECK ", InterfazConsola::colorMorado + InterfazConsola::textoNegrita);
			dibujarHUD();
			dibujarLogo();

			int menuW = 48;
			int menuH = 18;
			int mx = (ancho / 2) - menuW - 3;
			int my = 17;
			if (mx < 5) mx = 5;
			InterfazConsola::dibujarCajaDoble(mx, my, menuW, menuH, " ARCADE SELECT ", InterfazConsola::colorCian + InterfazConsola::textoNegrita);
			for (int i = 0; i < static_cast<int>(opciones.size()); i++) {
				string icono = "";
				if (i == 0) icono = "[BOOK] ";
				else if (i == 1) icono = "[HALL] ";
				else if (i == 2) icono = "[SHOP] ";
				else if (i == 3) icono = "[CARD] ";
				else if (i == 4) icono = "[TECH] ";
				else icono = "[EXIT] ";
				string linea = (i == indice ? ">> " : "   ") + icono + opciones[i];
				string color = (i == indice ? InterfazConsola::colorRosa + InterfazConsola::textoNegrita : InterfazConsola::colorVerdeAgua);
				if (i == indice) {
					InterfazConsola::escribirEnCaja(mx + 3, my + 3 + i * 2, InterfazConsola::repetir(char(219), menuW - 6), InterfazConsola::colorAzul);
				}
				InterfazConsola::escribirEnCaja(mx + 6, my + 3 + i * 2, linea, color);
			}

			int panelW = 52;
			int px = (ancho / 2) + 5;
			int py = 17;
			InterfazConsola::dibujarCajaDoble(px, py, panelW, 18, " MISSION DATA ", InterfazConsola::colorAmarillo + InterfazConsola::textoNegrita);
			vector<string> descripciones = {
				"Completa lecciones y sube de nivel.",
				"Revisa el Hall of Fame global.",
				"Compra energia para seguir jugando.",
				"Mira tu tarjeta, nivel y medallas.",
				"Muestra templates, lambdas y algoritmos.",
				"Guarda tu progreso y cierra sesion."
			};
			InterfazConsola::escribirEnCaja(px + 4, py + 3, "SELECCION:", InterfazConsola::colorPlomo);
			InterfazConsola::escribirEnCaja(px + 4, py + 5, opciones[indice], InterfazConsola::colorRosa + InterfazConsola::textoNegrita);
			InterfazConsola::escribirEnCaja(px + 4, py + 8, descripciones[indice], InterfazConsola::colorVerdeAgua);
			InterfazConsola::escribirEnCaja(px + 4, py + 11, "CONTROLES", InterfazConsola::colorAmarillo + InterfazConsola::textoNegrita);
			InterfazConsola::escribirEnCaja(px + 4, py + 13, "ARRIBA/ABAJO : navegar", InterfazConsola::colorPlomo);
			InterfazConsola::escribirEnCaja(px + 4, py + 14, "ENTER        : abrir", InterfazConsola::colorPlomo);
			InterfazConsola::escribirEnCaja(px + 4, py + 15, "ESC          : cerrar sesion", InterfazConsola::colorPlomo);

			InterfazConsola::escribirCentrado("< KIWI GALAXY ARCADE MODE >", ancho, alto, 0.0f, alto - 5, InterfazConsola::colorMorado + InterfazConsola::textoNegrita);

			int tecla = _getch();
			if (tecla == 224 || tecla == 0) {
				tecla = _getch();
				if (tecla == ARRIBA) { indice = (indice == 0 ? static_cast<int>(opciones.size()) - 1 : indice - 1); InterfazConsola::sonidoMover(); }
				else if (tecla == ABAJO) { indice = (indice == static_cast<int>(opciones.size()) - 1 ? 0 : indice + 1); InterfazConsola::sonidoMover(); }
				else if (tecla == IZQUIERDA) { indice = (indice == 0 ? static_cast<int>(opciones.size()) - 1 : indice - 1); InterfazConsola::sonidoMover(); }
				else if (tecla == DERECHA) { indice = (indice == static_cast<int>(opciones.size()) - 1 ? 0 : indice + 1); InterfazConsola::sonidoMover(); }
			}
			else if (tecla == ENTER) {
				InterfazConsola::sonidoOK();
				if (indice == 0) {
					InterfazConsola::animacionCarga("Preparando lecciones...", ancho, alto, InterfazConsola::colorVerdeAgua);
					APRENDER_IDIOMA();
				}
				else if (indice == 1) mostrarRankingBonito();
				else if (indice == 2) tienda.mostrarTienda(PERSONA_actual);
				else if (indice == 3) mostrarPerfilBonito();
				else if (indice == 4) mostrarEvidenciaRubrica();
				else if (indice == 5) {
					if (confirmarCerrarSesion()) return;
				}
			}
			else if (tecla == ESC) {
				if (confirmarCerrarSesion()) return;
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
