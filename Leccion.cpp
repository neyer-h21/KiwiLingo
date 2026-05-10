#include "pch.h"
#include "Leccion.h"

Leccion::Leccion() {}
Leccion::~Leccion() {}

int Leccion::getNum_ejercicios_por_leccion() { return ejercicios_por_leccion; }

void Leccion::agregar_ejercicio_cola(vector<Ejercicio> banco_preguntas) {
	if (banco_preguntas.empty()) {
		return;
	}

	//inicializa el generador de números aleatorios
	random_device rd;
	mt19937 generador(rd());

	//mezcla aleatoriamente el vector de preguntas
	shuffle(banco_preguntas.begin(), banco_preguntas.end(), generador);

	// FIX: Agregamos "&& i < banco_preguntas.size()" para no desbordar la memoria
	for (int i = 0; i < ejercicios_por_leccion && i < banco_preguntas.size(); i++) {
		ejercicios.Agregar_a_cola(banco_preguntas[i]);
	}
}

int Leccion::administrar_cola(char respuesta_usuario) {
	Ejercicio temp = ejercicios.Obtener_front();

	if (!temp.verificar_respuesta(respuesta_usuario)) {
		ejercicios.Agregar_a_cola(temp); //Si responde INCORRECTAMENTE, se vuelve a agregar el ejercicio al final de la cola
		ejercicios.Eliminar_frente();
		return 1;
	}
	else {
		ejercicios.Eliminar_frente(); //Caso contrario, se elimina el ejercicio de la cola
		return 0;
	}
}

void Leccion::cargar_leccion(int indice_leccion, vector<string> nombres_lecciones) {
	vector<vector<string>> tempArchivo = gestorArchivos.leerLineasString(nombres_lecciones[indice_leccion], '|');
	vector<Ejercicio> banco_preguntas;

	if (tempArchivo.empty()) {
		cout << "[SISTEMA] Oye, no pude cargar nada de: " << nombres_lecciones[indice_leccion] << endl;
		system("pause");
		return;
	}

	for (int j = 0; j < tempArchivo.size(); j++) {
		vector<string> ejercicio = tempArchivo[j];

		//Verificamos que la línea tenga la Pregunta + 3 Opciones + 1 Respuesta (5 partes)
		if (ejercicio.size() >= 5 && !ejercicio[4].empty()) {
			Ejercicio temp(ejercicio[0], { ejercicio[1], ejercicio[2], ejercicio[3] }, ejercicio[4][0], true);
			banco_preguntas.push_back(temp);
		}
	}

	agregar_ejercicio_cola(banco_preguntas);
}

int Leccion::ejecutar_leccion() {
	// Obtenemos las dimensiones de la pantalla para el centrado
	int ancho = InterfazConsola::getConsoleWidth();
	int alto = InterfazConsola::getConsoleHeight();
	float propX = 0.35f;
	float propY = 0.25f; // Empezamos a dibujar al 25% de altura

	if (ejercicios.isEmpty()) {
		InterfazConsola::escribirCentrado("No hay ejercicios en la cola.", ancho, alto, 0.5f, 0, InterfazConsola::colorRojo);
		InterfazConsola::gotoxy(ancho / 2 - 10, alto * 0.5f + 2);
		system("pause");
		return -1;
	}

	int ejercicios_erroneos = 0;
	int exp_local = 0;

	// ================= PRIMERA RONDA =================
	for (int i = 0; i < ejercicios_por_leccion; i++) {
		system("cls");

		Ejercicio temp = ejercicios.Obtener_front();

		// Título y Pregunta Centrados
		InterfazConsola::escribirCentrado("--- EJERCICIO " + to_string(i + 1) + " ---", ancho, alto, propY, -2, InterfazConsola::colorAmarillo + InterfazConsola::textoNegrita);
		InterfazConsola::escribirCentrado(temp.getPregunta(), ancho, alto, propY, 1, InterfazConsola::colorVerdeAgua);

		// Opciones alineadas
		vector<string>& temp_opciones = temp.getOpciones();
		for (int j = 0; j < 3; j++) {
			InterfazConsola::escribirEnPantalla(temp_opciones[j], ancho, alto, propX, propY, 4 + j);
		}

		// Ingreso de respuesta
		char op = ' ';
		InterfazConsola::escribirEnPantalla("Escriba su respuesta (a/b/c): ", ancho, alto, propX, propY, 9, InterfazConsola::colorVerde);
		cin >> op;
		// ---> CONVERSIÓN A MINÚSCULA AQUÍ <---
		op = tolower(op);
		int fallo = administrar_cola(op);
		ejercicios_erroneos += fallo;

		// Feedback visual instantáneo
		if (fallo == 0) {
			exp_local += 10;
			// Le mostramos al usuario que ganó 10 puntos por acertar a la primera
			InterfazConsola::escribirCentrado("¡Correcto! (+10 EXP)", ancho, alto, propY, 11, InterfazConsola::colorVerde + InterfazConsola::textoNegrita);
			Sleep(800);
		}
		else {
			InterfazConsola::escribirCentrado("Incorrecto. Se repetira al final.", ancho, alto, propY, 11, InterfazConsola::colorRojo + InterfazConsola::textoNegrita);
			Sleep(1200);
		}
	}

	// ================= PANTALLA DE REPASO =================
	if (ejercicios_erroneos > 0) {
		system("cls");
		InterfazConsola::escribirCentrado("Has respondido mal " + to_string(ejercicios_erroneos) + " ejercicios.", ancho, alto, 0.4f, 0, InterfazConsola::colorRojo);
		InterfazConsola::escribirCentrado("Tienes una segunda oportunidad para completarlos.", ancho, alto, 0.4f, 1, InterfazConsola::colorAmarillo);
		InterfazConsola::gotoxy(ancho / 2 - 15, alto * 0.4f + 3);
		system("pause");
	}

	// ================= SEGUNDA RONDA (REPASO) =================
	int intento_repaso = 1;
	while (!ejercicios.isEmpty()) {
		system("cls");
		Ejercicio temp = ejercicios.Obtener_front();

		InterfazConsola::escribirCentrado("--- REPASO " + to_string(intento_repaso) + " ---", ancho, alto, propY, -2, InterfazConsola::colorRosa + InterfazConsola::textoNegrita);
		InterfazConsola::escribirCentrado(temp.getPregunta(), ancho, alto, propY, 1, InterfazConsola::colorVerdeAgua);

		vector<string>& temp_opciones = temp.getOpciones();
		for (int j = 0; j < 3; j++) {
			InterfazConsola::escribirEnPantalla(temp_opciones[j], ancho, alto, propX, propY, 4 + j);
		}

		char op = ' ';
		InterfazConsola::escribirEnPantalla("Escriba su respuesta (a/b/c): ", ancho, alto, propX, propY, 9, InterfazConsola::colorVerde);
		cin >> op;
		// ---> CONVERSIÓN A MINÚSCULA AQUÍ <---
		op = tolower(op);
		int fallo = administrar_cola(op);

		if (fallo == 0) {
			// ---> AQUI ESTÁ EL CAMBIO <---
			// Sumamos 5 de EXP por lograrlo en el repaso
			exp_local += 5;

			// Y le mostramos visualmente que ganó la mitad de puntos
			InterfazConsola::escribirCentrado("¡Bien hecho! (+5 EXP)", ancho, alto, propY, 11, InterfazConsola::colorVerde + InterfazConsola::textoNegrita);
			Sleep(800);
			intento_repaso++;
		}
		else {
			InterfazConsola::escribirCentrado("Incorrecto. Intentalo de nuevo.", ancho, alto, propY, 11, InterfazConsola::colorRojo + InterfazConsola::textoNegrita);
			Sleep(1200);
		}
	}

	return exp_local;
}
