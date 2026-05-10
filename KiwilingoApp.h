#pragma once

#include "Interfazconsola.h"
#include "ListaDoble.h"
#include "Persona.h"
#include "Curso.h"
#include <conio.h>
#include "Leccion.h"
#include "Pila.h"
#include "Ranking.h"
#include "Tienda.h"
using namespace std;
using namespace System;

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

	void guardarPersonas();
	void cargarPersonas();
	void inyectarUsuariosPrueba();
	void menu(string ventana);
	void APRENDER_IDIOMA();


public:
	KiwilingoApp();
	~KiwilingoApp();
	static void DibujarLogoInicial();
	void Empezar();

private:
	void menuInicial(int& opcion);
	bool iniciar_sesion();
	bool registrarse();
	void menu_Principal();
};
