#include "pch.h"
#include "Ejercicio.h"

Ejercicio::Ejercicio() {
	pregunta = "";
	respuesta = ' ';
}

Ejercicio::Ejercicio(string pregunta, vector<string> opciones, char respuesta, bool verdadero) {
	this->pregunta = pregunta;
	this->opciones = opciones;
	this->respuesta = respuesta;
}

string Ejercicio::getPregunta() { return pregunta; }
vector<string> Ejercicio::getOpciones() { return opciones; }
char Ejercicio::getRespuesta() { return respuesta; }

bool Ejercicio::verificar_respuesta(char respuesta_usuario) {
	if (respuesta_usuario == getRespuesta()) return true;
	else { return false; };
}