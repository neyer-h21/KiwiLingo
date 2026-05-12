#pragma once
#include <string>
#include <sstream>
#include "Progreso.h"
using namespace std;

class Persona {
private:
	string nombre_usuario;
	string contrasena;
	int experiencia;
	int experienciaIngles;
	int experienciaAleman;
	int monedaKiwi;
	int energia;
	Progreso miProgreso;

public:
	Persona();
	Persona(string nombre_usuario, string contrasena);
	string getNombreUsuario();
	string getIdiomas();
	string getContrasena();
	int getExperiencia();
	int getExperienciaIngles();
	int getExperienciaAleman();
	int getMonedaKiwi();
	int getEnergia();

	bool getMedallaU1INGLES();
	bool getMedallaU2INGLES();
	bool getMedallaU1ALEMAN();
	bool getMedallaU2ALEMAN();

	void setAgregarExperienciaIngles(int exp);
	void setAgregarExperienciaAleman(int exp);
	void setAgregarMonedaKiwi(int moneda);
	void setActivarIngles();
	void setActivarAleman();
	void setCompletarCursoIngles();
	void setCompletarCursoAleman();

	void setActivarUnidadInglesPorNumero(int u);
	void setActivarUnidadAlemanPorNumero(int u);

	void setActivarLeccionInglesPorNumero(int l);
	void setActivarLeccionAlemanPorNumero(int l);

	void setDesactivarLeccionInglesPorNumero(int l);
	void setDesactivarLeccionAlemanPorNumero(int l);
	void setEnergiaInfinita();

	void gastarEnergia(int costo);

	bool getInglesActivo_o_no();
	bool getAlemanActivo_o_no();
	bool getSe_completoCursoIngles_o_no();
	bool getSe_completoCursoAleman_o_no();
	bool getUnidadInglesActivo_o_no(int u);
	bool getUnidadAlemanActivo_o_no(int u);
	bool getLeccionInglesActivo_o_no(int l);
	bool getLeccionAlemanActivo_o_no(int l);

	string serializar();

	void deserializar(vector<string>& datosLinea);
};
