#include "pch.h"
#include "GestorArchivoService.h"

GestorArchivoService::GestorArchivoService() {};

// ===== GUARDAR archivo de TEXTO (una linea) =====
void GestorArchivoService::guardar(string nombreArchivo, vector<int> datos, char delimitador) {
	ofstream archivo(nombreArchivo);
	if (archivo.is_open()) {
		for (int i = 0; i < datos.size(); i++) {
			archivo << datos[i];
			if (i < datos.size() - 1) {
				archivo << delimitador;
			}
		}
		archivo.close();
	}
};
void GestorArchivoService::guardar(string nombreArchivo, vector<string> datos, char delimitador) {
	ofstream archivo(nombreArchivo);
	if (archivo.is_open()) {
		for (int i = 0; i < datos.size(); i++) {
			archivo << datos[i];
			if (i < datos.size() - 1) {
				archivo << delimitador;
			}
		}
		archivo.close();
	}
};

// ===== GUARDAR archivo de TEXTO (multiples lineas) =====
void GestorArchivoService::guardarLineas(string nombreArchivo, vector<vector<int>> lineas, char delimitador) {
	ofstream archivo(nombreArchivo);
	if (archivo.is_open()) {
		for (int i = 0; i < lineas.size(); i++) {
			// Guardar cada linea (cada objeto)
			for (int j = 0; j < lineas[i].size(); j++) {
				archivo << lineas[i][j];
				if (j < lineas[i].size() - 1) {
					archivo << delimitador;
				}
			}
			// Salto de linea al final de cada objeto
			if (i < lineas.size() - 1) {
				archivo << endl;
			}
		}
		archivo.close();
	}
};
void GestorArchivoService::guardarLineas(string nombreArchivo, vector<vector<string>> lineas, char delimitador) {
	ofstream archivo(nombreArchivo);
	if (archivo.is_open()) {
		for (int i = 0; i < lineas.size(); i++) {
			for (int j = 0; j < lineas[i].size(); j++) {
				archivo << lineas[i][j];
				if (j < lineas[i].size() - 1) {
					archivo << delimitador;
				}
			}
			if (i < lineas.size() - 1) {
				archivo << endl;
			}
		}
		archivo.close();
	}
};

// ===== LEER archivo de TEXTO (una linea) =====
vector<int> GestorArchivoService::leerInt(string nombreArchivo, char delimitador) {
	vector<int> datos;
	ifstream archivo(nombreArchivo);

	if (archivo.is_open()) {
		string linea;
		if (getline(archivo, linea)) {
			stringstream ss(linea);
			string valor;

			while (getline(ss, valor, delimitador)) {
				datos.push_back(stoi(valor));
			}
		}
		archivo.close();
	}

	return datos;
}
vector<string> GestorArchivoService::leerString(string nombreArchivo, char delimitador) {
	vector<string> datos;
	ifstream archivo(nombreArchivo);

	if (archivo.is_open()) {
		string linea;
		if (getline(archivo, linea)) {
			stringstream ss(linea);
			string valor;

			while (getline(ss, valor, delimitador)) {
				datos.push_back(valor);
			}
		}
		archivo.close();
	}

	return datos;
};

// ===== LEER archivo de TEXTO (multiples lineas) =====
vector<vector<int>> GestorArchivoService::leerLineasInt(string nombreArchivo, char delimitador) {
	vector<vector<int>> lineas;
	ifstream archivo(nombreArchivo);

	if (archivo.is_open()) {
		string linea;
		while (getline(archivo, linea)) {
			vector<int> datosLinea;
			stringstream ss(linea);
			string valor;

			while (getline(ss, valor, delimitador)) {
				datosLinea.push_back(stoi(valor));
			}
			lineas.push_back(datosLinea);
		}
		archivo.close();
	}

	return lineas;
}
vector<vector<string>> GestorArchivoService::leerLineasString(string nombreArchivo, char delimitador) {
	vector<vector<string>> lineas;
	ifstream archivo(nombreArchivo);

	if (archivo.is_open()) {
		string linea;
		while (getline(archivo, linea)) {
			vector<string> datosLinea;
			stringstream ss(linea);
			string valor;

			while (getline(ss, valor, delimitador)) {
				datosLinea.push_back(valor);
			}
			lineas.push_back(datosLinea);
		}
		archivo.close();
	}
	else {
		// MENSAJE DE ERROR CLAVE
		cout << "ERROR: No se pudo abrir el archivo '" << nombreArchivo << "'.\n";
		cout << "Verifica que el archivo exista y este en el directorio correcto.\n";
	}

	return lineas;
};

// ===== LEER todas las lineas de un archivo (sin delimitador) =====
vector<string> GestorArchivoService::leerTodasLineas(string nombreArchivo) {
	vector<string> lineas;
	ifstream archivo(nombreArchivo);

	if (archivo.is_open()) {
		string linea;
		while (getline(archivo, linea)) {
			lineas.push_back(linea);
		}
		archivo.close();
	}

	return lineas;
};

// ===== UTILIDADES =====
bool GestorArchivoService::archivoExiste(string nombreArchivo) {
	ifstream archivo(nombreArchivo);
	return archivo.good();
};