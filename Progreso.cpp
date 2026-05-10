#include "pch.h"
#include "Progreso.h"

Progreso::Progreso() {
	matriz = {
		// esta llevando el curso[0][0] / completo el curso[0][1] / Unidad_1_activo[0][2]/ Unidad_2_activo[0][3] / Leccion_1_activo [0][4]/ Leccion_2_activo[0][5]
		/*Ingles*/	{false, false, false, false, false, false},
		// esta llevando el curso[1][0] / completo el curso[1][1] / Unidad_1_activo[1][2]/ Unidad_2_activo[1][3] / Leccion_1_activo [1][4]/ Leccion_2_activo[1][5]
		/*Aleman*/	{false, false, false, false, false, false}
	};

}
bool Progreso::getValor(int idioma, int index) { return matriz[idioma][index]; }
void Progreso::setValor(int idioma, int index, bool val) { matriz[idioma][index] = val; }
vector<vector<bool>>& Progreso::getMatriz() { return matriz; }