#pragma once
#include <iostream>
#include <vector>
using namespace std;

class Ejercicio {
private:
	string pregunta;
	vector<string> opciones;
	char respuesta;

public:
	Ejercicio();
	Ejercicio(string pregunta, vector<string> opciones, char respuesta, bool verdadero);
	string getPregunta();
	vector<string> getOpciones();
	char getRespuesta();
	bool verificar_respuesta(char respuesta_usuario);
};