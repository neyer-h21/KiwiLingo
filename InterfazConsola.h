#pragma once
#include <string>
#include <vector>
#include <iostream>


#include <windows.h>
using namespace std;

class InterfazConsola {
public:

	static string colorVerde;
	static string colorRosa;
	static string colorAzul;
	static string colorAmarillo;
	static string colorRojo;
	static string colorPlomo;
	static string colorVerdeAgua;
	static string colorReset;
	static string textoNegrita;
	static string textoSubrayado;
	static string textoParpadeo;

	static string colorMorado;
	static string colorCian;
	static string colorNaranja;


	// Estilos
	static const string tNegrita;
	static const string tSubrayado;
	static const string tParpadeo;

	static void gotoxy(short x, short y);

	static int getConsoleWidth();
	static int getConsoleHeight();

	static void escribirCentrado(string texto, int anchoPantalla, int altoPantalla, float proporcionY, int ajusteY = 0, string color = "");

	static void escribirEnPantalla(string texto, int anchoPantalla, int altoPantalla, float proporcionX, float proporcionY, int ajusteY = 0, string color = "");

	// Función para configurar la consola antes de dibujar
	static void ConfigurarConsola();
	static void dibujarArteASCII(const vector<string>& arte, string color, int offsetX, int offsetY, int ancho, int alto);

};
