#include "pch.h"
#include "Curso.h"

Curso::Curso(string id, int cantUnidades) : idioma(id) {
	unidades.push_back(new Unidad(id, true)); // La primera siempre es accesible
	for (int i = 1; i < cantUnidades; i++) {
		unidades.push_back(new Unidad(id, false));
	}
}
Curso::~Curso() {
	for (auto u : unidades) delete u;
}