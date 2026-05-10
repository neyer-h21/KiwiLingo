#pragma once
#include "Persona.h"
#include <vector>
#include "ListaDoble.h"
#include "Interfazconsola.h"
#include <conio.h>
const int ARRIBA = 72;
const int ABAJO = 80;
const int ENTER = 13;
const int ESC = 27;
const int IZQUIERDA = 75;
const int DERECHA = 77;

using namespace std;
using namespace System;

class Ranking {
public:
	// Algoritmo de desordenamiento de Fisher-Yates (Para la opción aleatoria)
	static void fisherYates(vector<Persona*>& A);
	static void mostrarRanking(ListaDoble<Persona*>& PERSONAS_lista, Persona*& PERSONA_actual, int  ancho, int alto);
	static void listarPersonalizado(ListaDoble<Persona*>& PERSONAS_lista, int ancho, int alto);
};