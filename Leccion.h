#pragma once
#include "Interfazconsola.h"
#include "Cola.h"
#include "GestorArchivoService.h"
#include "Ejercicio.h"
#include <random>
class Leccion {
private:
	const int ejercicios_por_leccion = 4;
	Cola<Ejercicio> ejercicios;

	GestorArchivoService gestorArchivos;

public:
	Leccion();
	~Leccion();

	int getNum_ejercicios_por_leccion();
	void agregar_ejercicio_cola(vector<Ejercicio> banco_preguntas);
	int administrar_cola(char respuesta_usuario);
	void cargar_leccion(int indice_leccion, vector<string> nombres_lecciones);
	int ejecutar_leccion();


};