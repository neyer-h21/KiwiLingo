#include "pch.h"
#include "Unidad.h"


Unidad::Unidad() {
	idioma = "";
}
Unidad::Unidad(string idioma, bool unidad_acceso) {
	this->idioma = idioma;

	this->lecciones_acceso.push_back(true);
	for (int i = 0; i < this->lecciones_por_unidad; i++) {
		this->lecciones_acceso.push_back(false);
	}
	this->unidad_acceso = unidad_acceso;

}
Unidad::~Unidad() {}

string Unidad::getIdioma() { return idioma; }

void Unidad::set_leccion_acceso(int indice_leccion) {
	lecciones_acceso[indice_leccion] = true;
}

bool Unidad::get_leccion_acceso(int indice_leccion) {
	return lecciones_acceso[indice_leccion];
}

bool Unidad::get_unidad_acceso() { return unidad_acceso; }

bool Unidad::verificar_todas_lecciones_completas() {
	for (bool acceso : lecciones_acceso) {
		if (!acceso) return false;
	}
	return true;
}