#include "pch.h"
#include "Persona.h"

Persona::Persona() {
	nombre_usuario = "";
	contrasena = "";
	experiencia = 0;
	monedaKiwi = 0;
	energia = 0;
	// El progreso ya se inicializa falso por defecto arriba
}
Persona::Persona(string nombre_usuario, string contrasena) {
	this->nombre_usuario = nombre_usuario;
	this->contrasena = contrasena;
	this->experiencia = 0;
	this->experienciaIngles = 0;
	this->experienciaAleman = 0;
	this->monedaKiwi = 5; // PRUEBA REALIDAD 5
	this->energia = 15;
}
string Persona::getNombreUsuario() { return nombre_usuario; }
string Persona::getIdiomas() {
	if (miProgreso.getValor(0, 0) && miProgreso.getValor(1, 0)) return "Ingles / Aleman";
	if (miProgreso.getValor(0, 0)) return "Ingles";
	if (miProgreso.getValor(1, 0)) return "Aleman";
	return "Ninguno";
}
string Persona::getContrasena() { return contrasena; }
int Persona::getExperiencia() { return experiencia; }
int Persona::getExperienciaIngles() { return experienciaIngles; }
int Persona::getExperienciaAleman() { return experienciaAleman; }
int Persona::getMonedaKiwi() { return monedaKiwi; }
int Persona::getEnergia() { return energia; }

bool Persona::getMedallaU1INGLES() { return miProgreso.getValor(0, 3); }
bool Persona::getMedallaU2INGLES() { return miProgreso.getValor(0, 1); }
bool Persona::getMedallaU1ALEMAN() { return miProgreso.getValor(1, 3); }
bool Persona::getMedallaU2ALEMAN() { return miProgreso.getValor(1, 1); }

void Persona::setAgregarExperienciaIngles(int exp) { experienciaIngles += exp; experiencia += exp; }
void Persona::setAgregarExperienciaAleman(int exp) { experienciaAleman += exp; experiencia += exp; }
void Persona::setAgregarMonedaKiwi(int moneda) { monedaKiwi += moneda; }
void Persona::setActivarIngles() { miProgreso.setValor(0, 0, true); }
void Persona::setActivarAleman() { miProgreso.setValor(1, 0, true); }
void Persona::setCompletarCursoIngles() { miProgreso.setValor(0, 1, true); }
void Persona::setCompletarCursoAleman() { miProgreso.setValor(1, 1, true); }

void Persona::setActivarUnidadInglesPorNumero(int u) { if (u == 1) miProgreso.setValor(0, 2, true); else miProgreso.setValor(0, 3, true); }
void Persona::setActivarUnidadAlemanPorNumero(int u) { if (u == 1) miProgreso.setValor(1, 2, true); else miProgreso.setValor(1, 3, true); }

void Persona::setActivarLeccionInglesPorNumero(int l) { if (l == 1) miProgreso.setValor(0, 4, true); else miProgreso.setValor(0, 5, true); }
void Persona::setActivarLeccionAlemanPorNumero(int l) { if (l == 1) miProgreso.setValor(1, 4, true); else miProgreso.setValor(1, 5, true); }

void Persona::setDesactivarLeccionInglesPorNumero(int l) { if (l == 2) miProgreso.setValor(0, 5, false); }
void Persona::setDesactivarLeccionAlemanPorNumero(int l) { if (l == 2) miProgreso.setValor(1, 5, false); }
void Persona::setEnergiaInfinita() { energia = 9999; monedaKiwi -= 10; }

void Persona::gastarEnergia(int costo) {
	if (energia < 9000) { // Si no compró la energía infinita
		energia -= costo;
	}
}

bool Persona::getInglesActivo_o_no() { return miProgreso.getValor(0, 0); }
bool Persona::getAlemanActivo_o_no() { return miProgreso.getValor(1, 0); }
bool Persona::getSe_completoCursoIngles_o_no() { return miProgreso.getValor(0, 1); }
bool Persona::getSe_completoCursoAleman_o_no() { return miProgreso.getValor(1, 1); }
bool Persona::getUnidadInglesActivo_o_no(int u) { return u == 1 ? miProgreso.getValor(0, 2) : miProgreso.getValor(0, 3); }
bool Persona::getUnidadAlemanActivo_o_no(int u) { return u == 1 ? miProgreso.getValor(1, 2) : miProgreso.getValor(1, 3); }
bool Persona::getLeccionInglesActivo_o_no(int l) { return l == 1 ? miProgreso.getValor(0, 4) : miProgreso.getValor(0, 5); }
bool Persona::getLeccionAlemanActivo_o_no(int l) { return l == 1 ? miProgreso.getValor(1, 4) : miProgreso.getValor(1, 5); }

string Persona::serializar() {
	stringstream ss;
	ss << nombre_usuario << "|" << contrasena << "|" << experienciaIngles << "|" << experienciaAleman << "|" << experiencia << "|" << monedaKiwi << "|" << energia << "|";
	auto& matriz = miProgreso.getMatriz();
	for (int i = 0; i < matriz.size(); i++) {
		for (int j = 0; j < matriz[i].size(); j++) {
			ss << (matriz[i][j] ? "1" : "0");
			if (!(i == matriz.size() - 1 && j == matriz[i].size() - 1)) ss << "|";
		}
	}
	return ss.str();
}

void Persona::deserializar(vector<string>& datosLinea) {
	// 7 atributos base + 12 celdas booleanas de progreso = 19
	if (datosLinea.size() >= 19) {
		nombre_usuario = datosLinea[0];
		contrasena = datosLinea[1];
		experienciaIngles = stoi(datosLinea[2]);
		experienciaAleman = stoi(datosLinea[3]);
		experiencia = stoi(datosLinea[4]);
		monedaKiwi = stoi(datosLinea[5]);
		energia = stoi(datosLinea[6]);

		int index = 7; // <--- CORRECCIÓN VITAL: Ahora la matriz empieza en la posición 7
		auto& matriz = miProgreso.getMatriz();
		for (int i = 0; i < matriz.size(); i++) {
			for (int j = 0; j < matriz[i].size(); j++) {
				miProgreso.setValor(i, j, datosLinea[index] == "1");
				index++;
			}
		}
	}
}