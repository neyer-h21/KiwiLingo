#include "pch.h"
#include "Ranking.h"

// Algoritmo de desordenamiento de Fisher-Yates (Para la opción aleatoria)
void Ranking::fisherYates(vector<Persona*>& A) {
	int n = static_cast<int>(A.size());
	for (int i = n - 1; i > 0; i--) {
		int j = rand() % (i + 1);
		swap(A[i], A[j]);
	}
}
void Ranking::mostrarRanking(ListaDoble<Persona*>& PERSONAS_lista, Persona*& PERSONA_actual, int  ancho, int alto) {
	// 1. Para ordenar a los usuarios de MAYOR a MENOR experiencia:
	PERSONAS_lista.ordenar([](Persona* a, Persona* b) {
		return a->getExperiencia() > b->getExperiencia(); // Cambia el < para invertir orden
		});

	bool dentroDelTop = false;

	// 1. Mostrar el TOP 5
	// Agregamos la validación i < PERSONAS_lista.longitud() por si hay menos de 5 personas registradas
	for (uint i = 0; i < 5 && i < PERSONAS_lista.longitud(); i++)
	{
		Persona** temp = PERSONAS_lista.obtenerPos(i);
		if (temp != nullptr)
		{
			Persona* actual = *temp;

			// ¡Truco Pro! Comparamos directamente los punteros en lugar de los strings
			if (actual == PERSONA_actual)
			{
				dentroDelTop = true;

				InterfazConsola::escribirEnPantalla("TU PUESTO <[ " + to_string(i + 1) + " ]> : " + actual->getNombreUsuario(), ancho, alto, 0.45f, i * 0.1f + 0.25f, 0, InterfazConsola::colorAzul);
				InterfazConsola::escribirEnPantalla("EXP : " + to_string(actual->getExperiencia()), ancho, alto, 0.45f, i * 0.1f + 0.25f, 1, InterfazConsola::colorAzul);
				InterfazConsola::escribirEnPantalla("IDIOMA: " + actual->getIdiomas(), ancho, alto, 0.45f, i * 0.1f + 0.25f, 2, InterfazConsola::colorAzul);
			}
			else
			{
				InterfazConsola::escribirEnPantalla("TOP <[ " + to_string(i + 1) + " ]> : " + actual->getNombreUsuario(), ancho, alto, 0.45f, i * 0.1f + 0.25f, 0, InterfazConsola::colorVerdeAgua);
				InterfazConsola::escribirEnPantalla("EXP : " + to_string(actual->getExperiencia()), ancho, alto, 0.45f, i * 0.1f + 0.25f, 1, InterfazConsola::colorVerdeAgua);
				InterfazConsola::escribirEnPantalla("IDIOMA: " + actual->getIdiomas(), ancho, alto, 0.45f, i * 0.1f + 0.25f, 2, InterfazConsola::colorVerdeAgua);
			}


		}
	}

	// 2. Si no está en el Top 5, lo mostramos abajo
	if (!dentroDelTop && PERSONA_actual != nullptr)
	{
		int miPuesto = PERSONAS_lista.obtenerPuesto(PERSONA_actual);

		if (miPuesto != -1) {
			// Dibujamos un separador para que se note que saltamos lugares en el ranking
			InterfazConsola::escribirEnPantalla("-------------------------------------------------", ancho, alto, 0.40f, 5 * 0.1f + 0.25f, 0, InterfazConsola::colorAmarillo);

			// Dibujamos la posición actual del usuario (usamos el índice 6 para bajar más en la Y)
			InterfazConsola::escribirEnPantalla("TU PUESTO <[ " + to_string(miPuesto) + " ]> : " + PERSONA_actual->getNombreUsuario(), ancho, alto, 0.45f, 6 * 0.1f + 0.25f, 0);
			InterfazConsola::escribirEnPantalla("EXP : " + to_string(PERSONA_actual->getExperiencia()), ancho, alto, 0.45f, 6 * 0.1f + 0.25f, 1);
			InterfazConsola::escribirEnPantalla("IDIOMA: " + PERSONA_actual->getIdiomas(), ancho, alto, 0.45f, 6 * 0.1f + 0.25f, 2);
		}
	}

	InterfazConsola::escribirEnPantalla("PRESIONE [7] PARA LISTA PERSONALIZADA", ancho, alto, 0.1f, 0.5f, 0, InterfazConsola::colorPlomo);
}
void Ranking::listarPersonalizado(ListaDoble<Persona*>& PERSONAS_lista, int ancho, int alto) {
	Console::Clear();
	int op = -1;

	float propX = 0.35f;
	float propY = 0.3f;
	// =========================================================================
	// NUEVA FUNCIÓN LAMBDA: Paginación Inteligente
	// =========================================================================
	auto imprimirPaginado = [&](string titulo, vector<Persona*>& resultados, int tipoExp) {
		int totalResultados = static_cast<int>(resultados.size());
		int pageSize = 20; // Límite de usuarios por página

		// Si no hay resultados, asumimos 1 página vacía. Si hay, dividimos y redondeamos hacia arriba
		int totalPaginas = (totalResultados == 0) ? 1 : (totalResultados + pageSize - 1) / pageSize;
		int paginaActual = 1;

		while (true) {
			Console::Clear();
			InterfazConsola::escribirCentrado("=== " + titulo + " ===", ancho, alto, 0.10f, 0, InterfazConsola::colorRosa);

			if (totalResultados == 0) {
				InterfazConsola::escribirCentrado("No hay usuarios que cumplan el filtro.", ancho, alto, 0.3f, 0, InterfazConsola::colorRojo);
			}
			else {
				// Calculamos qué usuarios mostrar en esta página específica
				int inicio = (paginaActual - 1) * pageSize;
				int fin = min(inicio + pageSize, totalResultados);
				int lineaY = 0;

				for (int i = inicio; i < fin; i++) {
					Persona* p = resultados[i];
					int expMostrar = (tipoExp == 1) ? p->getExperienciaIngles() : (tipoExp == 2) ? p->getExperienciaAleman() : p->getExperiencia();

					string texto = to_string(i + 1) + ". " + p->getNombreUsuario() + " | EXP: " + to_string(expMostrar) + " | Cursos: " + p->getIdiomas();

					// Imprimimos con espacio simple (lineaY) para que quepan 20 usuarios sin deformar la pantalla
					InterfazConsola::escribirEnPantalla(texto, ancho, alto, 0.25f, 0.15f, lineaY, InterfazConsola::colorVerdeAgua);
					lineaY++;
				}
			}

			// ================= PIE DE PÁGINA DINÁMICO =================
			if (totalPaginas > 1) {
				// Si hay MÁS de 20, habilitamos la información de navegación
				InterfazConsola::escribirCentrado("< Pagina " + to_string(paginaActual) + " de " + to_string(totalPaginas) + " >", ancho, alto, 0.85f, 0, InterfazConsola::colorAmarillo);
				InterfazConsola::escribirCentrado("Usa <- IZQ y DER -> para navegar | ESC para volver", ancho, alto, 0.90f, 0, InterfazConsola::colorPlomo);
			}
			else {
				// Si hay 20 o MENOS, solo mostramos la opción de salir
				InterfazConsola::escribirCentrado("Presiona ESC para volver", ancho, alto, 0.90f, 0, InterfazConsola::colorPlomo);
			}

			// ================= CAPTURA DE TECLAS =================
			int tecla = _getch();
			if (tecla == 224 || tecla == 0) {
				tecla = _getch(); // Captura de tecla extendida (Flechas)
				// SOLO permitimos navegar si hay más de 1 página
				if (totalPaginas > 1) {
					if (tecla == DERECHA && paginaActual < totalPaginas) paginaActual++;
					else if (tecla == IZQUIERDA && paginaActual > 1) paginaActual--;
				}
			}
			else if (tecla == ESC) {
				Console::Clear();
				break; // Salimos de la paginación y volvemos al sub-menú
			}
		}
		};

	// Función Lambda auxiliar para guardar los usuarios en un vector antes de enviarlos a paginar
	auto filtrarUsuarios = [&](function<bool(Persona*)> filtro) {
		vector<Persona*> temp;
		for (auto p : PERSONAS_lista) {
			if (filtro(p)) temp.push_back(p);
		}
		return temp;
		};

	auto menu = [&]() {
		InterfazConsola::escribirEnPantalla("[1] LISTAR TODOS LOS USUARIOS ALEATORIOS:", ancho, alto, propX, propY, 0, InterfazConsola::colorAmarillo);
		InterfazConsola::escribirEnPantalla("[2] LISTAR POR EXP E IDIOMA ALEMAN:", ancho, alto, propX, propY, 1, InterfazConsola::colorAmarillo);
		InterfazConsola::escribirEnPantalla("[3] LISTAR POR EXP E IDIOMA INGLES:", ancho, alto, propX, propY, 2, InterfazConsola::colorAmarillo);
		InterfazConsola::escribirEnPantalla("[4] LISTAR POR EXP E IDIOMA INGLES/ALEMAN:", ancho, alto, propX, propY, 3, InterfazConsola::colorAmarillo);
		InterfazConsola::escribirEnPantalla("[5] LISTAR POR ORDEN ALFABETICO:", ancho, alto, propX, propY, 4, InterfazConsola::colorAmarillo);
		InterfazConsola::escribirEnPantalla("[0] VOLVER ATRAS/EXIT:", ancho, alto, propX, propY, 5, InterfazConsola::colorAmarillo);
		InterfazConsola::escribirEnPantalla("SELECCIONA UNA OPCION: ", ancho, alto, propX, propY, 6, InterfazConsola::colorAmarillo);
		do
		{
			cin >> op;
		} while (op < 0 || op > 5);
		return op;
		};

	while (true) {
		Console::Clear(); // Limpiamos la pantalla siempre que volvemos al menú de listas
		switch (menu()) {
		case 0:
			return;
		case 1: { // Aleatorio
			// Obtenemos todos, desordenamos, e imprimimos
			vector<Persona*> temp = filtrarUsuarios([](Persona* p) { return true; });
			fisherYates(temp);
			imprimirPaginado("LISTA ALEATORIA", temp, 0);
			break;
		}
		case 2: { // QuickSort + Alemán
			PERSONAS_lista.ordenarQuick([](Persona* a, Persona* b) { return a->getExperienciaAleman() > b->getExperienciaAleman(); });
			vector<Persona*> temp = filtrarUsuarios([](Persona* p) { return p->getAlemanActivo_o_no(); });
			imprimirPaginado("TOPS EN ALEMAN", temp, 2);
			break;
		}
		case 3: { // ShellSort + Inglés
			PERSONAS_lista.ordenarShell([](Persona* a, Persona* b) { return a->getExperienciaIngles() > b->getExperienciaIngles(); });
			vector<Persona*> temp = filtrarUsuarios([](Persona* p) { return p->getInglesActivo_o_no(); });
			imprimirPaginado("TOPS EN INGLES", temp, 1);
			break;
		}
		case 4: { // MergeSort + Ambos
			PERSONAS_lista.ordenar([](Persona* a, Persona* b) { return a->getExperiencia() > b->getExperiencia(); });
			vector<Persona*> temp = filtrarUsuarios([](Persona* p) { return p->getAlemanActivo_o_no() && p->getInglesActivo_o_no(); });
			imprimirPaginado("TOPS BILINGUES (AMBOS IDIOMAS)", temp, 0);
			break;
		}
		case 5: { // Alfabético
			PERSONAS_lista.ordenarQuick([](Persona* a, Persona* b) { return a->getNombreUsuario() < b->getNombreUsuario(); });
			vector<Persona*> temp = filtrarUsuarios([](Persona* p) { return true; });
			imprimirPaginado("ORDEN ALFABETICO (A-Z)", temp, 0);
			break;
		}
		}
	}
};