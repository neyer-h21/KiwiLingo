#pragma once
#include <string>
#include <iostream>
#include <vector>
using namespace std;

class Unidad {
private:
	string idioma;
	vector<bool> lecciones_acceso;
	const int lecciones_por_unidad = 2;
	bool unidad_acceso;

public:
	Unidad();
	Unidad(string idioma, bool unidad_acceso);
	~Unidad();
	string getIdioma();
	void set_leccion_acceso(int indice_leccion);
	bool get_leccion_acceso(int indice_leccion);
	bool get_unidad_acceso();
	bool verificar_todas_lecciones_completas();
};
