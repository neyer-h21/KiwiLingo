#pragma once
#include "Unidad.h"
class Curso {
private:
	string idioma;
	vector<Unidad*> unidades;
public:
	Curso(string id, int cantUnidades);
	~Curso();
};