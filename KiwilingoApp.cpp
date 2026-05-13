#include "pch.h"
#include "KiwilingoApp.h"

void KiwilingoApp::guardarPersonas() {
	GestorArchivoService gestor;
	vector<string> lineasGuardar;
	for (auto persona : PERSONAS_lista) {
		lineasGuardar.push_back(persona->serializar());
	}
	gestor.guardarLineas(ARCHIVO_PERSONAS, { lineasGuardar }, '\n');
}

void KiwilingoApp::cargarPersonas() {
	GestorArchivoService gestor;
	if (gestor.archivoExiste(ARCHIVO_PERSONAS)) {
		vector<vector<string>> datosArchivo = gestor.leerLineasString(ARCHIVO_PERSONAS, '|');
		for (vector<string> fila : datosArchivo) {
			Persona* nuevaPersona = new Persona();
			nuevaPersona->deserializar(fila);
			PERSONAS_lista.agregaFinal(nuevaPersona);
		}
	}
}


void KiwilingoApp::inyectarUsuariosPrueba() {

	vector<string> usuariosBase = {
		"NEYER", "JUAN", "MARIA", "SATO", "PEPE", "ANITA",
		"CARLOS", "LAURA", "JULIAN", "SOFIA", "MATHEO", "ROBERTO",
		"DIEGO", "VALENTINA", "LUCAS", "CAMILA"
	};

	random_device rd;
	mt19937 generador(rd());
	uniform_int_distribution<int> distribucionNombres(0, static_cast<int>(usuariosBase.size()) - 1);
	// Aumentamos el rango de experiencia para que el ranking sea más variado
	uniform_int_distribution<int> distribucionExp(10, 500);
	// Generador para elegir el idioma al azar (1: Inglés, 2: Alemán, 3: Ambos)
	uniform_int_distribution<int> distribucionIdiomas(1, 3);

	// Bucle de exactamente 50 usuarios
	for (uint i = 1; i <= 50; i++)
	{
		int indiceAleatorio = distribucionNombres(generador);

		// Creamos un nombre ÚNICO combinando el nombre base con el número de iteración
		string nombreUnico = usuariosBase[indiceAleatorio] + "_" + to_string(i);

		Persona* nuevaPersona = new Persona(nombreUnico, "12345");

		int opcionIdioma = distribucionIdiomas(generador);

		// Dependiendo de la suerte, el usuario de prueba tendrá Inglés, Alemán o ambos
		if (opcionIdioma == 1 || opcionIdioma == 3) {
			nuevaPersona->setActivarIngles();
			nuevaPersona->setActivarUnidadInglesPorNumero(1);
			nuevaPersona->setActivarLeccionInglesPorNumero(1);
			nuevaPersona->setAgregarExperienciaIngles(distribucionExp(generador));
		}
		if (opcionIdioma == 2 || opcionIdioma == 3) {
			nuevaPersona->setActivarAleman();
			nuevaPersona->setActivarUnidadAlemanPorNumero(1);
			nuevaPersona->setActivarLeccionAlemanPorNumero(1);
			// Le damos un multiplicador aleatorio para que la experiencia no sea simétrica
			nuevaPersona->setAgregarExperienciaAleman(distribucionExp(generador) + 40);
		}

		PERSONAS_lista.agregaFinal(nuevaPersona);
	}


}


void KiwilingoApp::menu(string ventana) {
	system("cls"); // Limpia la consola

	// Obtenemos el tamaño de la pantalla una sola vez
	int ancho = InterfazConsola::getConsoleWidth();
	int alto = InterfazConsola::getConsoleHeight();
	float propX = 0.35f; // Mueve el bloque horizontalmente (35% de la pantalla)
	float propY = 0.35f; // Mueve el bloque verticalmente (35% de la pantalla)

	int profundidad = historial_ventanas.contarElementos();
	if (profundidad > 0) {
		InterfazConsola::escribirEnPantalla("Profundidad de navegacion: Nivel " + to_string(profundidad), ancho, alto, propX, propY, -2, InterfazConsola::colorVerdeAgua);
	}
	InterfazConsola::escribirEnPantalla("- - - - - - - - MENU DE OPCIONES - - - - - - - -", ancho, alto, propX, propY, 0, InterfazConsola::colorAmarillo);

	if (ventana == "v_main") {
		InterfazConsola::escribirEnPantalla("Bienvenido(a), selecciona una opcion con el teclado para comenzar:", ancho, alto, propX - 0.05f, propY, 2);
		InterfazConsola::escribirEnPantalla("[1] Aprender un idioma", ancho, alto, propX, propY, 4);
		InterfazConsola::escribirEnPantalla("[0] Salir", ancho, alto, propX, propY, 5);
	}
	else if (ventana == "v_idioma") {
		InterfazConsola::escribirEnPantalla("Selecciona el idioma a aprender:", ancho, alto, propX, propY, 2);
		InterfazConsola::escribirEnPantalla("[1] Ingles", ancho, alto, propX, propY, 4);
		InterfazConsola::escribirEnPantalla("[2] Aleman", ancho, alto, propX, propY, 5);
		InterfazConsola::escribirEnPantalla("Presiona ESPACIO para regresar.", ancho, alto, propX, propY, 7, InterfazConsola::colorPlomo);
	}
	else if (ventana == "v_unidad") {
		InterfazConsola::escribirEnPantalla("Selecciona la unidad a aprender:", ancho, alto, propX, propY, 2);
		InterfazConsola::escribirEnPantalla("[1] Unidad 1", ancho, alto, propX, propY, 4);
		InterfazConsola::escribirEnPantalla("[2] Unidad 2", ancho, alto, propX, propY, 5);
		InterfazConsola::escribirEnPantalla("Presiona ESPACIO para regresar.", ancho, alto, propX, propY, 7, InterfazConsola::colorPlomo);
	}
	else if (ventana == "v_leccion") {
		InterfazConsola::escribirEnPantalla("Selecciona la leccion a aprender:", ancho, alto, propX, propY, 2);
		InterfazConsola::escribirEnPantalla("[1] Leccion 1", ancho, alto, propX, propY, 4);
		InterfazConsola::escribirEnPantalla("[2] Leccion 2", ancho, alto, propX, propY, 5);
		InterfazConsola::escribirEnPantalla("Presiona ESPACIO para regresar.", ancho, alto, propX, propY, 7, InterfazConsola::colorPlomo);
	}
}

void KiwilingoApp::APRENDER_IDIOMA() {
	string ventana_actual = "v_main";
	string idioma_actual = " ";
	int unidad_actual = 0;
	int ancho = InterfazConsola::getConsoleWidth();
	int alto = InterfazConsola::getConsoleHeight();
	float propX = 0.35f;
	float propY = 0.35f;

	char op;

	do {
		menu(ventana_actual);
		op = _getch();

		// ==================== LÓGICA DE NAVEGACIÓN Y VALIDACIONES ====================
		if (ventana_actual == "v_main") {
			if (op == '1') {
				historial_ventanas.Agregar_a_cima(ventana_actual);
				ventana_actual = "v_idioma";
			}
		}
		else if (ventana_actual == "v_idioma") {
			if (op == '1') {
				// VALIDACIÓN: ¿Tiene el curso de Inglés activo?
				if (PERSONA_actual->getInglesActivo_o_no()) {
					historial_ventanas.Agregar_a_cima(ventana_actual);
					ventana_actual = "v_unidad";
					idioma_actual = "Ingles";
				}
				else {
					InterfazConsola::escribirEnPantalla("[!] No estas inscrito en el curso de Ingles.", ancho, alto, propX, propY, 10, InterfazConsola::colorRojo);
					Sleep(1500);
				}
			}
			else if (op == '2') {
				// VALIDACIÓN: ¿Tiene el curso de Alemán activo?
				if (PERSONA_actual->getAlemanActivo_o_no()) {
					historial_ventanas.Agregar_a_cima(ventana_actual);
					ventana_actual = "v_unidad";
					idioma_actual = "Aleman";
				}
				else {
					InterfazConsola::escribirEnPantalla("[!] No estas inscrito en el curso de Aleman.", ancho, alto, propX, propY, 10, InterfazConsola::colorRojo);
					Sleep(1500);
				}
			}
		}
		else if (ventana_actual == "v_unidad") {
			int uni_num = (op == '1') ? 1 : ((op == '2') ? 2 : 0);
			if (uni_num != 0) {
				bool acceso_unidad = false;

				// VALIDACIÓN: ¿Tiene la Unidad desbloqueada?
				if (idioma_actual == "Ingles") acceso_unidad = PERSONA_actual->getUnidadInglesActivo_o_no(uni_num);
				else if (idioma_actual == "Aleman") acceso_unidad = PERSONA_actual->getUnidadAlemanActivo_o_no(uni_num);

				if (acceso_unidad) {
					historial_ventanas.Agregar_a_cima(ventana_actual);
					ventana_actual = "v_leccion";
					unidad_actual = uni_num - 1; // Para cálculos de índice (0 o 1)
				}
				else {
					InterfazConsola::escribirEnPantalla("[CANDADO] Unidad bloqueada. Completa la anterior primero.", ancho, alto, propX, propY, 10, InterfazConsola::colorAmarillo);
					Sleep(1500);
				}
			}
		}
		else if (ventana_actual == "v_leccion") {
			int lec_num = (op == '1') ? 1 : ((op == '2') ? 2 : 0);
			if (lec_num != 0) {
				bool acceso_leccion = false;

				// VALIDACIÓN: ¿Tiene la Lección desbloqueada?
				if (idioma_actual == "Ingles") acceso_leccion = PERSONA_actual->getLeccionInglesActivo_o_no(lec_num);
				else if (idioma_actual == "Aleman") acceso_leccion = PERSONA_actual->getLeccionAlemanActivo_o_no(lec_num);

				if (acceso_leccion) {

					// ==================== SISTEMA DE ENERGÍA ====================
					if (PERSONA_actual->getEnergia() < 8) {
						InterfazConsola::escribirEnPantalla("[!] ENERGIA INSUFICIENTE. La leccion cuesta 8 y tienes " + to_string(PERSONA_actual->getEnergia()) + ".", ancho, alto, propX, propY, 10, InterfazConsola::colorRojo);
						InterfazConsola::escribirEnPantalla("Visita la Tienda en el Menu Principal.", ancho, alto, propX, propY, 11, InterfazConsola::colorPlomo);
						Sleep(2500);
					}
					else {
						// 1. Descontar energía antes de entrar
						PERSONA_actual->gastarEnergia(8);

						// 2. Cargar el archivo correspondiente
						int indice_global = (lec_num - 1) + (unidad_actual * unidades_por_idioma);
						if (idioma_actual == "Ingles") leccion->cargar_leccion(indice_global, nombres_leccion_EN);
						else leccion->cargar_leccion(indice_global, nombres_leccion_AL);

						// 3. Ejecutar y recibir la experiencia
						int exp_ganada = leccion->ejecutar_leccion();

						// 4. Lógica post-lección (Recompensas y Desbloqueos)
						if (exp_ganada >= 0) {
							if (idioma_actual == "Ingles") {
								PERSONA_actual->setAgregarExperienciaIngles(exp_ganada);
							}
							else if (idioma_actual == "Aleman") {
								PERSONA_actual->setAgregarExperienciaAleman(exp_ganada);
							}

							PERSONA_actual->setAgregarMonedaKiwi(5); // Recompensa de 5 kiwis

							// PANTALLA DE VICTORIA REDISEÑADA
							Console::Clear();
							InterfazConsola::escribirCentrado("==============================================", ancho, alto, 0.4f, 0, InterfazConsola::colorVerde);
							InterfazConsola::escribirCentrado("¡LECCION SUPERADA!", ancho, alto, 0.4f, 2, InterfazConsola::colorVerde + InterfazConsola::textoNegrita + InterfazConsola::textoParpadeo);
							InterfazConsola::escribirCentrado("+ " + to_string(exp_ganada) + " EXP agregada a tu perfil.", ancho, alto, 0.4f, 4, InterfazConsola::colorVerdeAgua);
							InterfazConsola::escribirCentrado("+ 5 KIWIS obtenidos.", ancho, alto, 0.4f, 5, InterfazConsola::colorAmarillo);
							InterfazConsola::escribirCentrado("==============================================", ancho, alto, 0.4f, 7, InterfazConsola::colorVerde);

							// LÓGICA DE PROGRESO (Desbloquear la siguiente y Medallas)
							if (idioma_actual == "Ingles") {
								if (unidad_actual == 0 && lec_num == 1) {
									PERSONA_actual->setActivarLeccionInglesPorNumero(2); // Desbloquea U1-L2
								}
								else if (unidad_actual == 0 && lec_num == 2) {
									PERSONA_actual->setActivarUnidadInglesPorNumero(2);  // Desbloquea U2 (Enciende Medalla 1)
									PERSONA_actual->setDesactivarLeccionInglesPorNumero(2); // Bloquea la L2 para la nueva unidad
								}
								else if (unidad_actual == 1 && lec_num == 1) {
									PERSONA_actual->setActivarLeccionInglesPorNumero(2); // Desbloquea U2-L2
								}
								else if (unidad_actual == 1 && lec_num == 2) {
									PERSONA_actual->setCompletarCursoIngles(); // Completa el curso (Enciende Medalla 2)
								}
							}
							else if (idioma_actual == "Aleman") {
								if (unidad_actual == 0 && lec_num == 1) {
									PERSONA_actual->setActivarLeccionAlemanPorNumero(2);
								}
								else if (unidad_actual == 0 && lec_num == 2) {
									PERSONA_actual->setActivarUnidadAlemanPorNumero(2);
									PERSONA_actual->setDesactivarLeccionAlemanPorNumero(2);
								}
								else if (unidad_actual == 1 && lec_num == 1) {
									PERSONA_actual->setActivarLeccionAlemanPorNumero(2);
								}
								else if (unidad_actual == 1 && lec_num == 2) {
									PERSONA_actual->setCompletarCursoAleman();
								}
							}

							// Acomodamos el cursor al centro para que el "Presione una tecla" de system("pause") se vea ordenado
							InterfazConsola::gotoxy(static_cast<short>(ancho / 2 - 15), static_cast<short>(alto * 0.4f + 9));
							system("pause");
						}
					}
				}
				else {
					InterfazConsola::escribirEnPantalla("[CANDADO] No tienes acceso a esta leccion aun.", ancho, alto, propX, propY, 10, InterfazConsola::colorAmarillo);
					Sleep(1500);
				}
			}
		}

		// LÓGICA PARA REGRESAR CON SPACEBAR 
		if (op == ' ' && ventana_actual != "v_main") {
			if (!historial_ventanas.isEmpty()) {
				ventana_actual = historial_ventanas.get_Cima_dato();
				historial_ventanas.Eliminar_cima();
			}
		}

	} while (op != '0' || ventana_actual != "v_main");
}


KiwilingoApp::KiwilingoApp() {
		cursoIngles = new Curso("Ingles", 2);
		cursoAleman = new Curso("Aleman", 2);
		leccion = new Leccion();
		PERSONA_actual = nullptr;
	}
KiwilingoApp::~KiwilingoApp() {
		delete cursoIngles;
		delete cursoAleman;
		delete leccion;
	}

void KiwilingoApp::DibujarLogoInicial() {
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                                                                                                                                               " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                                                                                                                                               " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                                                                                                                                               " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                                                                                                                                               " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                                                                                                                   %                           " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                                                                                 :-:.                        ==    .     @@:                   " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                                                                    .+*########*******########**-        =*             @@@   @@               " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                                                               +**##**-                        +*###*+     .    .-=-    @@   @@*               " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                                                           **#**+         -+++++++++++++++=         =*****    ==:@@.=.   @   @@                " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                                                        ****.      =++++++==------------===++++++=    ..=-=+* =-@@@-==           -@-           " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                                                     ****     -++++==---------------------------==+-%=  +#* *  ==.:==                          " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                                                  :***     ++++=-----------::..........:----------=:#%   .@   .= ..     @#                     " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                                                +**+    +++=--====-----::. *@@@@@@@@@@@%...:-----===:.####-=*               @=@@@@@@           " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                                              ***-   -*+==----=  =---::.@@@   -::--:::-- @@..::---  =------==+*-     @#     @%#####@           " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                                            +**+   =+==-------====-::.@@  --======---===-- %@:::-====-----:--==.-*  @-      @@@@@@@@           " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                                 ++        *++   ++==-------------:.+@  -=====..-====-===:==.@@.:---=.*---*#:=+..++*.                          " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                                         *+*   =+==----=++==-----::@@ -====:.=====--===-.=     @::----:**-- ==+.:=-==+   -@@@     -            " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                                        *++   +==------=  ==-----::@ ==-==.-=     .=-...=  +@@  @.:-------==..+=--:=--:##    :   -==           " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                                      =+*   ++=--------=   =----- @.:==-=.-=   @@   ==-:=. @@@  @  .     ..:- ---#-= # --   ***                " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                           +         +++   +==---------=+=+=----:.@ ==--=.=.    @@@ .=: .- @@@@@@@@@@@@@@@@@@@=--..:.--:.=#  =+*               " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                                    +++   +=--------------------:%@ =---=.-=  @@@@@  =.@@@                      @@@:.::-=-==   +*              " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                                   +++   +=---=++=--------------:@@ =-=-==.=   @@@-  .@   :=@@@@#*-@@@@@@@@@@@@@@@@-@@@.::=+=   +*       +=:   " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                                  +++   +=---=+..++=----------::.@@ -----=.==       =@@@#..  -@@@@ :....  ...-@@:. .  @@@:-=+=  .++      -=    " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                                 =++   +=-----.:-. =----------:@@.@*----===:.-=====:--:@@@@@@=-:%%.---:. @@=.- --- @@=. .:--==+  -++           " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                                 ++   +=-----+ . .+=-------::. @....@@@--:--==========--:-:--:--@@:::..@@=  ##@+#% : .@@ :----+.  +++          " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                                ++   +=------=++++=------::.@@@@+@+....%@@@------:::::::::--=@@@..@  @=@--  ##--#  #  #+@ :---=+   ++          " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                               =+*  ==---------------::.:-@@..@....##-......@@@@@@@@@@@@@@@#.....@@ @@   -@@@@--@@@@@-   @.:---=+   ++         " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                               ++   +=--------==-::..--@@-..=:@@@+...:--==+.................-=:#.:@ @.####@ @@.-@@=-@@@@@@@.----+   ++.        " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                              =+*  ==--------=:..-@@@@-...#=+@  -@@@+#-..::::-==+=+======:::::...%@:@ . ..@:@@  ##@-####. @ ----=+   ++        " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                              ++   +=---------: @@.  ..-:#+@@ ------@@@@##*=....:::::::....-=*-@@@  @@@@##@-@@  ##@-...@@.@.-----+   ++        " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                              ++   +-----------@:@-. @-:*-#@ -@.=----:--@@@@@@%#########@@@@@@.@-#@%@ - -==---------+%=  @-:-----=+  +++       " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                             ==+  ==----------.@@-@.  ##.@@ -@ -==--=------:---+#%@%@%#-@.=-+..#@:@:@@ =@@  ##@-#.####@.+@ :------+   ++       " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                             ++=  +=----------:.@@@@# @@-@. @ -======-==---------------:@.::::: @:@:-#@.@@  =#@-######@@@.:-------+   ++       " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                             ++   +------------:.@@@%--. @#@ -=-======--:@%---===----=--@-:+@@@.@:@:---@@--@@@*:*-=+-@@ ::--------=-  ++       " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                             ++   +-------------:...:::.:@ :-==-=-----:-@@:-==---=-==--:@%%#    @-@:=+---*@@@@..@@@@ .::--===-----==  ++-      " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                             ++   +------=++=-------:: @@ ===--=-------@@:-=----=-------@   .:-.@@@:+++=--:::-*@...::---=++ +==---=+  ++=      " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                             ++   +------=  =-------:#@ ------------:@@*--------=--===-:@@@@@@@@+@=:::::---*@@*.:-------=     =---=+  +==      " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                             ++   +------=++=-------:@#----------:@@@:=--=-----==---==-%@:@-#@-@-@@@@@@@@@@  .::--------=++ +==---=+  ++:      " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                             ++   +-----------------: @@@@@@@@@@@@::-------------------------:--@ ... .....:-----===------===-----+:  ++       " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                             +=+  +=-----------------::. . @=:::--+=--------=-==------------%=#@ :--------------=+==+=------------+   ++       " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                             ==+  ==------------=====-----:.@@---=+*@@#----------=-------%%--@@.:---------------=    =-----------=+  :++       " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                              ++   +------------=   =------:. @@-----=%@@@@---------@@@#---@@..:---======-------=+-=+=-----------=+  +++       " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                              ++:  +=-----------==++=--------:: @@@@@-*+++##==+%@@@*-:::@@@ .::---=--..:---------====------------+   ++        " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                              .+#  :+--------------------=+==--::. %@--+++=--@:----:@@@@@ ::------=.#. %+-=---------------------=+  =+*        " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                               *+   +=--------------------  #:----:.#@-:::-@@@@@@@@:::-@::--------=.@  .#-=---------------------+   ++         " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                         .      ++   +----------=========*@@#=+++++--.@@@@@+------@@@@#---=++++++++-*@@%-=++++=======----------=+  =+*         " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                                @=+  +=---------.   .:::: @: :.    .: -@ @.   .:. -@.@    .:.      :..# --:::::::    ---------=+   ++          " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                                 ++   -----***#+==#.      @@   . .:    @.@@@@-    .@.@@@@        .   @@.          #+*%####*=---   *++          " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                                 -+* =#++-=*   #++%%@%@=.            @@.......@@ @@.......@@                 -%@###@.    .-#*=*@ -=+           " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                                  =#+=---+@   **@:  :-++****#@@+@@@@@##@@@@@@@%%%%@@@@@@@@##@@@@@@@@@-=@**#%%#*==%.        .*--+*#@            " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                                   ==-=-=+          +@   %@#=-::::::::::::::::::::::::::::::::::::::::-=+##.  -*=:   @##%*  .%=--*             " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                                   =+--+@       =@%*%   -:  -+++@#+--=+*+-::==-==---=------=++=--=*%*+=#.     .++-.  #--=%  .-=--*             " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                                   *+-=#   -@   +--*-   @:  -#%   -*+@  %+@@==+**+---=*%@**% -#+-#   ##.  -@@@@@%%.  *##*%  .*=--*             " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                                   -*=*-   =*   @=-=   %%-  =@    -+*   #   -#   *=--+-   @.   #+%.  *%   @+     -@.        .*=-+@             " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                                    %=-=*#*+*:   #@   -==-  #     =@   -@   +*   #-=-=+   @      @-  .@   %*- -  .@%-..... #++--=-      :      " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                                    -==---==+#  .+    %=#-     @  -   -#%   @=   #----%   @%   .     .@-   =@@@   :=*##%##*+---=@              " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                                     ##+===--=##+-*  %+-+-    @*     %#*=   @-   #--=:@   #@   @.    .-##.      .-**+*+*=-====+#               " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                                      .@+---=*  %*%%@#==+=   #+#    -+=*-   %-   @###+@   @*  .%+%.   .*+#%%-=@%%##- =  +=-=+*@                " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                                        =++-* - @ @ - %**#*#+=-%-  -#=--   -*-        @   ++  ..++*#..++-=++#**-== % *:  ==+@                  " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                                          *%*###--@-      -%%%##*##*=--+@ -@*@........*-..@=#@@%*--=***-++*.- @@   -@#**##%                    " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                                             -%*+=-=# = +#   -  *--*=+#*#%#+==***+*+*+=+#*+++=+ ###-@- +*    .  -=*=++#%.                      " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                                                .@**#***+=@ - @ -  *% %  ---* %=@#@@%@#@ =--  % -- @@ : #+-@##*++*##@                          " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                                                    -*##*++=*=*=#  #* - %  @ @ @   -  :   *@  *      =#%+==+*##%@                              " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                                                         -%%*##+**+==+*++*-#:  @:%:- # - .%#=#+*##*++++**#@-                                   " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                                                               .+@######*#+++*++==+******=-++#**###%@-                                         " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                                                                         :-@%#+*#****++*%@@-.                                                  " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                                                                                                                                               " << InterfazConsola::colorReset;
		cout << endl << InterfazConsola::colorVerdeAgua << InterfazConsola::textoParpadeo << "                                                                                                 DERECHOS DE AUTOR 2026-1 UPC                                                  " << InterfazConsola::colorReset;
	}

	void KiwilingoApp::Empezar() {
		Console::CursorVisible = false;
		InterfazConsola::ConfigurarConsola();
		system("cls");

		cargarPersonas();
		if (PERSONAS_lista.esVacia()) inyectarUsuariosPrueba();
		int ancho = InterfazConsola::getConsoleWidth();
		int alto = InterfazConsola::getConsoleHeight();

		vector<string> agradecimiento = {
					" ..|\'\'\'.|                           ||                                                                                   \'||\'  |\'   ||               ||  \'||\'       ||                           .|. ",
					".|\'     \'  ... ..   ....     ....  ...   ....    ....     ... ...    ...   ... ..     ... ...   ....   ....   ... ..      || .\'    ...  ... ... ... ...   ||       ...  .. ...     ... .   ...   ||| ",
					"||    ....  ||\' \'\' \'\' .||  .|   \'\'  ||  \'\' .||  ||. \'      ||\'  || .|  \'|.  ||\' \'\'     ||  ||  ||. \'  \'\' .||   ||\' \'\'     ||\'|.     ||   ||  ||  |   ||   ||        ||   ||  ||   || ||  .|  \'|. \'|\' ",
					"\'|.    ||   ||     .|\' ||  ||       ||  .|\' ||  . \'|..     ||    | ||   ||  ||         ||  ||  . \'|.. .|\' ||   ||         ||  ||    ||    ||| |||    ||   ||        ||   ||  ||    |\'\'   ||   ||  |  ",
					" \'\'|...\'|  .||.    \'|..\'|\'  \'|...\' .||. \'|..\'|\' |\'..|\'     ||...\'   \'|..|\' .||.        \'|..\'|. |\'..|\' \'|..\'|\' .||.       .||.  ||. .||.    |   |    .||. .||.....| .||. .||. ||.  \'||||.  \'|..|\'  .  ",
					"                                                           ||                                                                                                                    .|....\'         \'|\' ",
					"                                                          \'\'\'\'                                                                                                                                       "
		};
		auto Creditos = [&]() {
			float posicionY = 0.4f;
			InterfazConsola::dibujarArteASCII(agradecimiento, InterfazConsola::colorAmarillo, 0, static_cast<int>(-0.3f * alto), ancho, alto);
			InterfazConsola::escribirCentrado("DESARROLLADORES", ancho, alto, posicionY, 0, InterfazConsola::colorCian);
			InterfazConsola::escribirCentrado("Abril Abigail Cirineo Sanchez", ancho, alto, posicionY, 3, InterfazConsola::colorAmarillo);
			InterfazConsola::escribirCentrado("Elem Neyer Morales Penadillo", ancho, alto, posicionY, 5, InterfazConsola::colorAmarillo);
			InterfazConsola::escribirCentrado("Matheo Fabian Anthony Astudillo Oliva", ancho, alto, posicionY, 7, InterfazConsola::colorAmarillo);


			InterfazConsola::escribirCentrado("Estructura de datos avanzados", ancho, alto, 0.7f, 0, InterfazConsola::colorVerde);

			InterfazConsola::escribirCentrado("2026-1", ancho, alto, 0.8f, 0, InterfazConsola::colorMorado);

		};

		DibujarLogoInicial();
		Sleep(4000);
		Console::Clear();

		int opcion = -1;
		bool acceder_menu_principal = false;
		while (true)
		{
			menuInicial(opcion);
			switch (opcion)
			{
			case 1:
				acceder_menu_principal = iniciar_sesion();
				break;
			case 2:
				acceder_menu_principal = registrarse();
				break;
			case 3:
				Console::Clear();
				Creditos();
				InterfazConsola::escribirCentrado("Presiona cualquier tecla para continuar...", InterfazConsola::getConsoleWidth(), InterfazConsola::getConsoleHeight(), 0.9f, 0, InterfazConsola::colorPlomo);
				system("pause>0");
				exit(0);

			}
			if (acceder_menu_principal)
			{
				menu_Principal();
				acceder_menu_principal = false; // Reiniciamos la variable para que no entre al menú principal sin pasar por el login/registro
				opcion = 1; // Reiniciamos la opción para que siempre seleccione "Iniciar Sesión" al volver al menú inicial
			}

		}
	}

	void KiwilingoApp::menuInicial(int& opcion) {
		Console::Clear();
		int ancho = InterfazConsola::getConsoleWidth();
		int alto = InterfazConsola::getConsoleHeight();
		int indiceSeleccion = 1; // Para saber qué opción está seleccionada (1 = Iniciar Sesión, 2 = Registrarse, 3 = Salir)
		vector <string> INICIAR_SESION = {
			"  ___       _      _              ____            _             ",
			" |_ _|_ __ (_) ___(_) __ _ _ __  / ___|  ___  ___(_) ___  _ __  ",
			"  | || \'_ \\| |/ __| |/ _` | \'__| \\___ \\ / _ \\/ __| |/ _ \\| \'_ \\ ",
			"  | || | | | | (__| | (_| | |     ___) |  __/\\__ \\ | (_) | | | |",
			" |___|_| |_|_|\\___|_|\\__,_|_|    |____/ \\___||___/_|\\___/|_| |_|"
		};
		vector <string> REGISTRARSE = {
			"  ____            _     _                           ",
			" |  _ \\ ___  __ _(_)___| |_ _ __ __ _ _ __ ___  ___ ",
			" | |_) / _ \\/ _` | / __| __| \\'__/ _` | \\'__/ __|/ _ \\",
			" |  _ <  __/ (_| | \\__ \\ |_| | | (_| | |  \\__ \\  __/",
			" |_| \\_\\___|\\__, |_|___/\\__|_|  \\__,_|_|  |___/\\___|",
			"            |___/                                   "
		};
		vector <string> SALIR = {
			"  ____        _ _      ",
			" / ___|  __ _| (_)_ __ ",
			" \\___ \\ / _` | | | \\\'__|",
			"  ___) | (_| | | | |   ",
			" |____/ \\__,_|_|_|_|   "
		};

		auto dibujarMenu = [&]() {
			InterfazConsola::dibujarArteASCII(INICIAR_SESION, [&]() {return (indiceSeleccion == 1) ? InterfazConsola::colorVerde + InterfazConsola::textoParpadeo : ""; }(), 0, -10, ancho, alto);
			InterfazConsola::dibujarArteASCII(REGISTRARSE, [&]() {return (indiceSeleccion == 2) ? InterfazConsola::colorVerde + InterfazConsola::textoParpadeo : ""; }(), 0, 0, ancho, alto);
			InterfazConsola::dibujarArteASCII(SALIR, [&]() {return (indiceSeleccion == 3) ? InterfazConsola::colorVerde + InterfazConsola::textoParpadeo : ""; }(), 0, 10, ancho, alto);
			};

		vector<string> qrInstruccion = {

			".....................................................................................................",
			".....................................................................................................",
			".....................................................................................................",
			"....  ..........................     ................  ....  ......  .........................  .....",
			"....  =@@@@@@@@@@@@@@@@@@@@@@@@.     :#@@@@@@@@@@@@*:  %@@@. :*@@*.  %@@@@@@@@@@@@@@@@@@@@@@@+  .....",
			"....  =@@@@@@@@@@@@@@@@@@@@@@@@.     :*@@@@@@@@@@@@*:..%@@@..:*@@+.  %@@@@@@@@@@@@@@@@@@@@@@@+  .....",
			"....  =@@@-                =@@@.         #@@@      =%@@@@@@@@%=      %@@#                :%@@+  .....",
			"....  =@@@-  .::::::::::.  =@@@. ..:::.  #@@@::::::=#%%%%%%%%#=::..  %@@#  .::::::::::.  :%@@+  .....",
			"....  =@@@-  -@@@@@@@@@%-  =@@@. .=@@%-  #@@@@@@@@@*:        :*@@*.  %@@#  :%@@@@@@@@@+  :%@@+  .....",
			"....  =@@@-  -@@@@@@@@@%-  =@@@. .=@@%-  +######%@@*:  ------=#@@*.  %@@#  :%@@@@@@@@@+  :%@@+  .....",
			"....  =@@@-  -@@@@@@@@@%-  =@@@. .=@@%-        .=@@*:  %@@@@@@@@@*.  %@@#  :%@@@@@@@@@+  :%@@+  .....",
			"....  =@@@-  -@@@@@@@@@%-  =@@@. .=@@%-  -======+**=.  %@@@@@@#**=.  %@@#  :%@@@@@@@@@+  :%@@+  .....",
			"....  =@@@-  -@@@@@@@@@%-  =@@@. .=@@%-  #@@@@@@*      %@@@@@%=      %@@#  :%@@@@@@@@@+  :%@@+  .....",
			"....  =@@@-  :+++++++++=:  =@@@. .=@@@*++++++@@@*  :+++++++@@%=      %@@#  .=+++++++++-  :%@@+  .....",
			"....  =@@@-                =@@@. .=@@@@@@-. .@@@*  =%@@:.  @@%=      %@@#                :%@@+  .....",
			"....  =@@@%%%%%%%%%%%%%%%%%%@@@. .=@@%=::#%%%:::=%%*:::#%%%:::*%%+.  %@@@%%%%%%%%%%%%%%%%%@@@+  .....",
			"....  =%@@@@@@@@@@@@@@@@@@@@@@@. .=@@%-..#@@@...=@@*:..%@@@. :*@@*.  #@@@@@@@@@@@@@@@@@@@@@@@+  .....",
			"....                             .=@@@@@@-. .@@@*  =%@@:.    :*@@*.                             .....",
			"....  .....  ................... .=@@@@@@-...@@@*..=%@@-.....:*@@+.  ..................         .....",
			"....  =@@@-  -@@@@@@@@@@@@@@@@@.     :#@@@@@@@@@@@@@@@@@@@@@@%=      %@@@@@@@@@@@@@@@@+         .....",
			"....  -%@@-  -@@@@@@@@@@@@@@@@@. ....:#@@@@@@@@@@@@@@@@@@@@@@%=  ....#@@@@@@@@@@@@@@@@=  .....  .....",
			"....         -@@@-     :#@@*.    .=@@@@@@-. .@@@@@@*:  %@@@@@%=  =@@@:. -@@@@@@+.        :%@@+  .....",
			"....  .....  -@@@-...  :#@@*.... .=@@@@@@-. .@@@@@@*:..#@@@@@%=..+@@@-..=@@@@@@+. .....  :%@@+  .....",
			"....  =@@@-  -@@@@@@*  :#@@@@@@.     :#@@-. .@@@@@@@@@@:.  @@@@@@@@@@@@@#  :%@@+. :%@@+         .....",
			"....  =@@@-  -@@@@@@*  :#@@@@@@. ....:#@@-. .@@@@@@@@@@-...@@@@@@@@@@@@@*  :#@@+. :#@@=         .....",
			"....  =@@@-     .#@@*  :#@@*.    .=@@@@@@-. .@@@*      %@@@. :*@@@@@@:.                         .....",
			"....  -*##:     .#@@#---*##+---  .=@@@%##=---###*--:.  *###---*##%@@@=-------------.  :------:  .....",
			"....            .#@@@@@%-  =@@@. .=@@%-  #@@@  .=@@*:      @@%=  =@@@@@@@@@@@@@@@@%:  +@@@@@@+  .....",
			"....  -%@@@@@@@@%-.......  ..... .=@@@@@@-:..  .=@@*:      ..:*@@+:.....=@@@@@@*:...  ...-%@@+  .....",
			"....  =@@@@@@@@@@-               .=@@@@@@-.    .=@@*:        :*@@*.     -@@@@@@+.        :%@@+  .....",
			"....  =@@@=::=@@@@%%%%%%%%%%%%%. ..::-%@@@%%#  .=@@*:  *%%%. ..::+%%%%%%*::-%@@+. .#%%=  .:::.  .....",
			"....  =@@@-  -@@@@@@@@@@@@@@@@@.     :#@@@@@@  .=@@*:  %@@@.     =@@@@@@#  :%@@+. :%@@+         .....",
			"....  =@@@-  -@@@@@@*::::::::::. .=%%@@@@@@@@  .=@@@@%%-:::.     .::::::.  ..::.. ..::+%%%%%%+  .....",
			"....  =@@@-  -@@@@@@*            .=@@@@@@@@@@  .=@@@@@@:.                             +@@@@@@+  .....",
			"....  =@@@-  ...:#@@*  :#@@@@@@. .=@@@@@@-...  .=@@@@@@:.  @@@@@@@@@@@@@@@@@@@@@@@%:  ...:%@@+  .....",
			"....  =@@@-     .#@@*  :#@@@@@@. .=@@@@@@-.    .=@@@@@@:.  @@@@@@@@@@@@@@@@@@@@@@@%:     :%@@+  .....",
			"....  .....     .....  ......... .=@@%-..#@@@@@@@@@*:....  ..:*@@*.........:%@@*....     :%@@+  .....",
			"....  .........................  .=@@%-  #@@@@@@@@@*:...     :*@@*.  ....  :%@@+.  ......:%@@+  .....",
			"....  =@@@@@@@@@@@@@@@@@@@@@@@@.  .....  ....@@@*..=%@@:.    :*@@*.  %@@#  :%@@+. :%@@@@@@@@@+  .....",
			"....  =@@@#****************%@@@. .:------.. .##*=  -*##==--. :*@@*.  +*#+  :%@@#=-=*########*=  .....",
			"....  =@@@-                =@@@. .=@@@@@@-.            %@@@. :*@@*.        :%@@@@@%:            .....",
			"....  =@@@-  :++++++++++:  =@@@. .=@@@*++:.    .:++-.  %@@@++*%@@%+++++++++*@@@@@@%:            .....",
			"....  =@@@-  -@@@@@@@@@%-  =@@@. .=@@%-        .=@@*:  %@@@@@@@@@@@@@@@@@@@@@@@@@@%:            .....",
			"....  =@@@-  -@@@@@@@@@%-  =@@@. .=@@%-     .***+==-.  -======#@@#=========+%@@#==-.  =******-  .....",
			"....  =@@@-  -@@@@@@@@@%-  =@@@. .=@@%-     .@@@*            :*@@*.        :%@@+.     +@@@@@@+  .....",
			"....  =@@@-  -@@@@@@@@@%-  =@@@. .=@@%-  +###---:  -*######. .:--+######+  :%@@+. .*##+--=@@@+  .....",
			"....  =@@@-  -@@@@@@@@@%-  =@@@. .=@@%-  #@@@      =%@@@@@@.     =@@@@@@#  :%@@+. :%@@+  :%@@+  .....",
			"....  =@@@-  .::::::::::.  =@@@. ..:::.  #@@@%%%%%%*-::::::.     =@@@@@@@%%%@@@@%%#-::+%%#-::.  .....",
			"....  =@@@-                =@@@.         #@@@@@@@@@*:            =@@@@@@@@@@@@@@@@%:  +@@%:     .....",
			"....  =@@@@@@@@@@@@@@@@@@@@@@@@. .=@@#-  #@@@...=@@@@@@@@@@.     .................:#@@@@@@@@@+  .....",
			"....  -%@@@@@@@@@@@@@@@@@@@@@@@. .=@@%-  #@@%  .=@@@@@@@@@@.                      :#@@@@@@@@@+  .....",
			"....                                                                                            .....",
			".....................................................................................................",
			"....................................................................................................."


		};


		dibujarMenu();
		while (true)
		{
			InterfazConsola::escribirCentrado("PRESIONE [5] PARA APRENDER A USAR EL PROGRAMA", ancho, alto, 0.9f, 0, InterfazConsola::colorMorado);
			if (_kbhit())
			{
				// 1. Guardamos la tecla presionada
				int tecla = _getch();

				// 2. Verificamos si es una tecla extendida (224 o 0)
				if (tecla == 224 || tecla == 0)
				{
					// Como es extendida, llamamos a _getch() de nuevo 
					// para obtener el código real de la flecha
					tecla = _getch();

					if (tecla == ARRIBA) {

						// Aquí lógica para subir en el menú
						if (indiceSeleccion <= 1)
						{
							indiceSeleccion = 3; // Si estamos en la opción 1, vamos a la 3
						}
						else
						{
							indiceSeleccion--; // Si estamos en la opción 2 o 3, bajamos uno
						}
					}
					else if (tecla == ABAJO) {

						// Aquí lógica para bajar en el menú
						if (indiceSeleccion >= 3)
						{
							indiceSeleccion = 1; // Si estamos en la opción 3, vamos a la 1
						}
						else
						{
							indiceSeleccion++; // Si estamos en la opción 1 o 2, subimos uno
						}
					}

					dibujarMenu();



				}
				else
				{
					// 3. Si no fue 224 o 0, es una tecla normal (letras, números, Enter)
					if (tecla == ENTER) {
						opcion = indiceSeleccion; // Guardamos la opción seleccionada
						break; // Rompe el while y sale
					}
					// Si quieres salir con la tecla ESC (código 27)
					else if (tecla == ESC) {
						opcion = 3; // Guardamos la opción seleccionada
						break; // Rompe el while y sale
					}
					else if (tecla == '5')
					{
						Console::Clear();
						//mostrar QR del readme de github
						InterfazConsola::dibujarArteASCII(qrInstruccion, InterfazConsola::textoNegrita, 0, 0, ancho, alto);
						system("pause>0");
						Console::Clear();
						dibujarMenu();
					}
				}
			}

		}

	}

	bool KiwilingoApp::iniciar_sesion() {
		float proporcionY = 0.4f; // Proporción vertical para el primer texto
		float proposicionX = 0.45f;
		// 1. Calculas el tamaño UNA SOLA VEZ al entrar a la pantalla
		int anchoPantalla = InterfazConsola::getConsoleWidth();
		int altoPantalla = InterfazConsola::getConsoleHeight();
		do {
			Console::Clear();
			InterfazConsola::escribirEnPantalla("INGRESE SU NOMBRE DE USUARIO: ", anchoPantalla, altoPantalla, proposicionX, proporcionY, 0);
			string usuario;
			getline(cin >> ws, usuario);

			// 1. Guardamos el puntero al puntero sin desreferenciar aún
			Persona** resultadoBusqueda = PERSONAS_lista.buscar([&](Persona* persona) {
				return persona->getNombreUsuario() == usuario;
				});

			// 2. Verificamos si encontró algo
			if (resultadoBusqueda != nullptr) {
				Persona* temp = *resultadoBusqueda; // Ahora sí es seguro extraer a la Persona

				while (true) {
					InterfazConsola::escribirEnPantalla("INGRESE SU CONTRASENA: ", anchoPantalla, altoPantalla, proposicionX, proporcionY, 1);
					string contrasena;
					getline(cin >> ws, contrasena);
					if (temp->getContrasena() == contrasena) {
						PERSONA_actual = temp; // Asignamos la Persona encontrada a la variable global
						return true; // Éxito
					}
					else {
						InterfazConsola::escribirEnPantalla("Contraseña incorrecta.", anchoPantalla, altoPantalla, proposicionX, proporcionY, 2);
						InterfazConsola::escribirEnPantalla("[1]Inténtalo de nuevo.", anchoPantalla, altoPantalla, proposicionX, proporcionY, 3);
						InterfazConsola::escribirEnPantalla("[0]SALIR.", anchoPantalla, altoPantalla, proposicionX, proporcionY, 4);

						if (_getch() == '0') return false;
						else
						{

							Console::Clear();
							InterfazConsola::escribirEnPantalla("INGRESE SU NOMBRE DE USUARIO: " + usuario, anchoPantalla, altoPantalla, proposicionX, proporcionY, 0);

						}
					}
				}
			}
			else {
				InterfazConsola::escribirEnPantalla("Usuario no encontrado.", anchoPantalla, altoPantalla, proposicionX, proporcionY, 1);
				InterfazConsola::escribirEnPantalla("[1]Inténtalo de nuevo.", anchoPantalla, altoPantalla, proposicionX, proporcionY, 2);
				InterfazConsola::escribirEnPantalla("[0]SALIR.", anchoPantalla, altoPantalla, proposicionX, proporcionY, 3);

				if (_getch() == '0') return false;

			}
		} while (true);
	}


	bool KiwilingoApp::registrarse() {

		float proporcionY = 0.4f; // Proporción vertical para el primer texto
		float proposicionX = 0.4f;
		// 1. Calculas el tamaño UNA SOLA VEZ al entrar a la pantalla
		int anchoPantalla = InterfazConsola::getConsoleWidth();
		int altoPantalla = InterfazConsola::getConsoleHeight();
		string usuario;
		while (true)
		{
			Console::Clear();
			InterfazConsola::escribirEnPantalla("CREE SU NOMBRE DE USUARIO: ", anchoPantalla, altoPantalla, proposicionX, proporcionY, 0);
			getline(cin >> ws, usuario);
			if (PERSONAS_lista.buscar([usuario](Persona* p) { return p->getNombreUsuario() == usuario; }) != nullptr)
			{
				InterfazConsola::escribirEnPantalla("ESTE NOMBRE DE USUARIO YA ESTA EN USO", anchoPantalla, altoPantalla, proposicionX, proporcionY, 2, InterfazConsola::colorRojo);
				InterfazConsola::escribirEnPantalla("", anchoPantalla, altoPantalla, proposicionX, proporcionY, 3);
				system("pause");
			}
			else
			{
				break;
			}
		}


		InterfazConsola::escribirEnPantalla("CREE SU CONTRASENA: ", anchoPantalla, altoPantalla, proposicionX, proporcionY, 1);
		string contrasena;
		getline(cin >> ws, contrasena);
		int opcion;
		do
		{
			InterfazConsola::escribirEnPantalla("ELIJA EL IDIOMA QUE VA A APRENDER ", anchoPantalla, altoPantalla, proposicionX, proporcionY, 2);
			InterfazConsola::escribirEnPantalla("[1] INGLES", anchoPantalla, altoPantalla, proposicionX, proporcionY, 3);
			InterfazConsola::escribirEnPantalla("[2] ALEMAN", anchoPantalla, altoPantalla, proposicionX, proporcionY, 4);
			InterfazConsola::escribirEnPantalla("[3] INGLES Y ALEMAN ", anchoPantalla, altoPantalla, proposicionX, proporcionY, 5);
			InterfazConsola::escribirEnPantalla("Opcion: ", anchoPantalla, altoPantalla, proposicionX, proporcionY, 6);
			cin >> opcion;
		} while (opcion < 1 || opcion >3);

		Persona* nuevaPersona = new Persona(usuario, contrasena);
		if (opcion == 1 || opcion == 3)
		{
			nuevaPersona->setActivarIngles();
			nuevaPersona->setActivarUnidadInglesPorNumero(1);
			nuevaPersona->setActivarLeccionInglesPorNumero(1);
		}
		if (opcion == 2 || opcion == 3)
		{
			nuevaPersona->setActivarAleman();
			nuevaPersona->setActivarUnidadAlemanPorNumero(1);
			nuevaPersona->setActivarLeccionAlemanPorNumero(1);
		}

		PERSONAS_lista.agregaFinal(nuevaPersona);
		InterfazConsola::escribirEnPantalla("Registro exitoso!!! ", anchoPantalla, altoPantalla, proposicionX, proporcionY, 7, InterfazConsola::colorVerde);
		InterfazConsola::escribirEnPantalla(usuario + " Por tu registro ganaste 5 monedas kiwis!!", anchoPantalla, altoPantalla, proposicionX, proporcionY, 8);
		InterfazConsola::escribirEnPantalla(" Lo necesitaras luego", anchoPantalla, altoPantalla, proposicionX, proporcionY, 9);
		InterfazConsola::escribirEnPantalla(" ", anchoPantalla, altoPantalla, proposicionX, proporcionY, 10);
		system("pause");
		PERSONA_actual = nuevaPersona; // Iniciamos sesión automáticamente con el nuevo usuario
		return true; // Simulamos que el registro fue exitoso
	}

	void KiwilingoApp::menu_Principal() {
		Console::Clear();
		// 1. Obtenemos las medidas reales de la pantalla actual
		int ancho = InterfazConsola::getConsoleWidth();
		int alto = InterfazConsola::getConsoleHeight();
		int indiceSeleccionado = 1; // Para saber qué opción está seleccionada (1 = Iniciar Sesión, 2 = Registrarse, 3 = Salir)
		int indiceBuscar = 1;
		bool dentroDelTop = false;
		vector <string> APRENDER = {
			"      __   __   ___       __   ___  __  ",
			" /\\  |__) |__) |__  |\\ | |  \\ |__  |__) ",
			"/~~\\ |    |  \\ |___ | \\| |__/ |___ |  \\ "
		};
		vector <string> RANKING = {
			" __                         __  ",
			"|__)  /\\  |\\ | |__/ | |\\ | / _` ",
			"|  \\ /~~\\ | \\| |  \\ | | \\| \\__> "

		};
		vector <string> TIENDA = {
			"___    ___       __       ",
			" |  | |__  |\\ | |  \\  /\\  ",
			" |  | |___ | \\| |__/ /~~\\ "

		};
		vector <string> PERFIL = {
			" __   ___  __   ___        ",
			"|__) |__  |__) |__  | |    ",
			"|    |___ |  \\ |    | |___ "


		};
		vector <string> CERRAR_SESION = {
			" __   ___  __   __        __      __   ___  __     __       ",
			"/  ` |__  |__) |__)  /\\  |__)    /__` |__  /__` | /  \\ |\\ | ",
			"\\__, |___ |  \\ |  \\ /~~\\ |  \\    .__/ |___ .__/ | \\__/ | \\| "

		};
		vector<string> LOGO = {

				"    , ___     __ __ __ __    __ __ __    __ __  __   ___    ___  ",
				"  `\\/{o,o}    || // || ||    || || ||    || ||\\ ||  // \\\\  // \\\\ ",
				"   / /)  )    ||<<  || \\\\ /\\ // || ||    || ||\\\\|| (( ___ ((   ))",
				"  /,--\"-\"-    || \\\\ ||  \\V/\\V/  || ||__| || || \\||  \\\\_||  \\\\_// ",
		};
		vector<string> RANKING_TOP_5 = {
						" _____ ___  ____    ____    ____      _    _   _ _  _____ _   _  ____   _  _______        _____ _   _ ",
						"|_   _/ _ \\|  _ \\  | ___|  |  _ \\    / \\  | \\ | | |/ /_ _| \\ | |/ ___| | |/ /_ _\\ \\      / /_ _| \\ | |",
						"  | || | | | |_) | |___ \\  | |_) |  / _ \\ |  \\| | \' / | ||  \\| | |  _  | \' / | | \\ \\ /\\ / / | ||  \\| |",
						"  | || |_| |  __/   ___) | |  _ <  / ___ \\| |\\  | . \\ | || |\\  | |_| | | . \\ | |  \\ V  V /  | || |\\  |",
						"  |_| \\___/|_|     |____/  |_| \\_\\/_/   \\_\\_| \\_|_|\\_\\___|_| \\_|\\____| |_|\\_\\___|  \\_/\\_/  |___|_| \\_|"
		};

		vector<string> USUARIO;
		string marco;

		string nombreUsuario = " USUARIO: " + PERSONA_actual->getNombreUsuario(); // aqui se define el nobre de usuario
		for (int i = 0; i < nombreUsuario.size() + 4; i++)
		{
			marco += "-";
		}
		USUARIO.push_back(marco);
		USUARIO.push_back("| " + nombreUsuario + " |");
		USUARIO.push_back(marco);



		vector<string> TIENDA_Energia_Item = {
							"=====================================================================",
							"||        |                                                         ||",
							"||      \\ | /     ___ _     ___ __  __ ___ _____  _    ____   ___   ||",
							"||       \\*/     |_ _| |   |_ _|  \\/  |_ _|_   _|/ \\  |  _ \\ / _ \\  ||",
							"||    --**O**--   | || |    | || |\\/| || |  | | / _ \\ | | | | | | | ||",
							"||       /*\\      | || |___ | || |  | || |  | |/ ___ \\| |_| | |_| | ||",
							"||      / | \\    |___|_____|___|_|  |_|___| |_/_/   \\_\\____/ \\___/  ||",
							"||        |	                                                     ||",
							"||                  [8] PARA COMPRAR       {10 KIWIS}                     ||",
							"====================================================================="

		};

		auto dibujarOrigenX = [&](const vector<string>& arte) {
			return  static_cast<int>((ancho - static_cast<int>(arte[0].length())) / 2) * -1; 
			};
		auto dibujarOrigenY = [&](const vector<string>& arte) {
			return  -static_cast<int>((alto / 2) - (arte.size() / 2));;
			};
		auto devolverVectorConMarco = [](vector<string>& vector, string texto, string marco, string lateralesI, string lateralesD) {
			string marcoArribayAbajo;
			for (int i = 0; i < texto.size() + lateralesI.size(); i++)
			{
				marcoArribayAbajo += marco;
			}
			vector.push_back(marcoArribayAbajo);
			vector.push_back(lateralesI + texto + lateralesD);
			vector.push_back(marcoArribayAbajo);


			};

		while (true)
		{


			//dibujar menu abajo
			InterfazConsola::dibujarArteASCII(APRENDER, [&]() { return (indiceBuscar == 1 && indiceSeleccionado != 1) ? InterfazConsola::colorRosa : (indiceSeleccionado == 1) ? InterfazConsola::colorVerde : ""; }(), -4 * ancho / 10, 9 * alto / 20, ancho, alto);
			InterfazConsola::dibujarArteASCII(RANKING, [&]() { return (indiceBuscar == 2 && indiceSeleccionado != 2) ? InterfazConsola::colorRosa : (indiceSeleccionado == 2) ? InterfazConsola::colorVerde : ""; }(), -2 * ancho / 10, 9 * alto / 20, ancho, alto);
			InterfazConsola::dibujarArteASCII(TIENDA, [&]() { return (indiceBuscar == 3 && indiceSeleccionado != 3) ? InterfazConsola::colorRosa : (indiceSeleccionado == 3) ? InterfazConsola::colorVerde : ""; }(), -ancho / 20, 9 * alto / 20, ancho, alto);
			InterfazConsola::dibujarArteASCII(PERFIL, [&]() { return (indiceBuscar == 4 && indiceSeleccionado != 4) ? InterfazConsola::colorRosa : (indiceSeleccionado == 4) ? InterfazConsola::colorVerde : ""; }(), 2 * ancho / 20, 9 * alto / 20, ancho, alto);
			InterfazConsola::dibujarArteASCII(CERRAR_SESION, [&]() { return (indiceBuscar == 5 && indiceSeleccionado != 5) ? InterfazConsola::colorRosa : (indiceSeleccionado == 5) ? InterfazConsola::colorVerde : ""; }(), ancho / 3, 9 * alto / 20, ancho, alto);
			InterfazConsola::dibujarArteASCII(LOGO, InterfazConsola::colorVerde, 2 * ancho / 6, -9 * alto / 20, ancho, alto);
			InterfazConsola::dibujarArteASCII(USUARIO, InterfazConsola::colorVerde, dibujarOrigenX(USUARIO) + 5, dibujarOrigenY(USUARIO) + 2, ancho, alto);
			vector<string> energia_cantidad_marco;

			string cantidad_Energia = "ENERGIA: " + to_string(PERSONA_actual->getEnergia());
			devolverVectorConMarco(energia_cantidad_marco, cantidad_Energia, "=", "|| ", " ||");
			vector<string> Energia_user = {
							"    |    ",
							"  \\ | /  ",
							"   \\*/   ",
							"--**O**--",
							"   /*\\   ",
							"  / | \\  ",
							"    |    "
			};

			InterfazConsola::dibujarArteASCII(Energia_user, InterfazConsola::colorVerde, 0, -18 * alto / 40, ancho, alto);
			InterfazConsola::dibujarArteASCII(energia_cantidad_marco, InterfazConsola::colorVerde, 3 * ancho / 40, -18 * alto / 40, ancho, alto);


			if (_kbhit())
			{
				int tecla = _getch();
				if (tecla == 224 || tecla == 0)
				{
					tecla = _getch();
					if (tecla == DERECHA)
					{
						if (indiceBuscar >= 5)
						{
							indiceBuscar = 5;

						}
						else
						{
							indiceBuscar++;
						}
					}
					else if (tecla == IZQUIERDA)
					{
						if (indiceBuscar <= 1)
						{
							indiceBuscar = 1;
						}
						else
						{
							indiceBuscar--;
						}
					}



				}
				else
				{
					if (tecla == ENTER && indiceSeleccionado != indiceBuscar)
					{
						indiceSeleccionado = indiceBuscar;
						Console::Clear();
						if (indiceSeleccionado == 2)
						{

							Ranking::mostrarRanking(PERSONAS_lista, PERSONA_actual, ancho, alto);
						}



					}
					else if (tecla == ESC)
					{
						break;
						//salir
					}
					else if (tecla == '8' && indiceSeleccionado == 3)
					{
						Tienda::intentarComprarEnergia(PERSONA_actual, ancho, alto, 0.45f, 0.5f);
					}
					else if (tecla == '2' && indiceSeleccionado == 1)
					{
						APRENDER_IDIOMA();
						Console::Clear();
					}
					else if (tecla == '7' && indiceSeleccionado == 2)
					{
						//LISTAR(ancho, alto);
						Ranking::listarPersonalizado(PERSONAS_lista, ancho, alto);
						Console::Clear();
						Ranking::mostrarRanking(PERSONAS_lista, PERSONA_actual, ancho, alto);
					}
				}
			}
			// pantalla funcionamiento pestañas
			if (indiceSeleccionado == 1)
			{
				InterfazConsola::escribirCentrado("Bienvenido a la seccion de APRENDER!", ancho, alto, 0.5f, 0, InterfazConsola::colorVerde);
				InterfazConsola::escribirCentrado("[2] Para empezar", ancho, alto, 0.5f, 1, InterfazConsola::colorVerde);
			}
			else if (indiceSeleccionado == 2)
			{
				InterfazConsola::dibujarArteASCII(RANKING_TOP_5, InterfazConsola::colorAmarillo, 0, -14 * alto / 40, ancho, alto);

			}
			else if (indiceSeleccionado == 3)
			{

				string cantidad_KIWIS = "KIWIS: " + to_string(PERSONA_actual->getMonedaKiwi());
				vector<string> KIWIS_user;
				devolverVectorConMarco(KIWIS_user, cantidad_KIWIS, "-", "| ", " |");
				InterfazConsola::dibujarArteASCII(KIWIS_user, InterfazConsola::colorVerde, dibujarOrigenX(KIWIS_user) + 5, dibujarOrigenY(KIWIS_user) + 6, ancho, alto);

				InterfazConsola::dibujarArteASCII(TIENDA_Energia_Item, InterfazConsola::colorVerde, 0, 0, ancho, alto);


				// TIENDA
			}
			else if (indiceSeleccionado == 4)
			{



				vector<string> nombreUSUARIO;
				string nombreUsuario = "USUARIO: " + PERSONA_actual->getNombreUsuario(); // aqui se define el nobre de usuario
				devolverVectorConMarco(nombreUSUARIO, nombreUsuario, "=", "|| ", " ||");

				vector<string> idiomaUSUARIO;
				string nombreIdioma = "IDIOMA: " + PERSONA_actual->getIdiomas(); // aqui se define el nobre de usuario
				devolverVectorConMarco(idiomaUSUARIO, nombreIdioma, "=", "|| ", " ||");

				vector<string> expUSUARIO;
				string cantidadExp = "EXP: +" + to_string(PERSONA_actual->getExperiencia()); // aqui se define el nobre de usuario
				devolverVectorConMarco(expUSUARIO, cantidadExp, "=", "|| ", " ||");

				vector<string> medallaUNIDAD1_igl;
				string medalla1U_igl = "___/<^ MEDALLA U1 IGL ^>\\___";
				devolverVectorConMarco(medallaUNIDAD1_igl, medalla1U_igl, "~", "|| ", " ||");

				vector<string> medallaUNIDAD2_igl;
				string medalla2U_igl = "___/<^ MEDALLA U2 IGL ^>\\___";
				devolverVectorConMarco(medallaUNIDAD2_igl, medalla2U_igl, "~", "|| ", " ||");

				vector<string> medallaUNIDAD1_alem;
				string medalla1U_alem = "___/<^ MEDALLA U1 ALEM ^>\\___";
				devolverVectorConMarco(medallaUNIDAD1_alem, medalla1U_alem, "~", "|| ", " ||");

				vector<string> medallaUNIDAD2_alem;
				string medalla2U_alem = "___/<^ MEDALLA U2 ALEM ^>\\___";
				devolverVectorConMarco(medallaUNIDAD2_alem, medalla2U_alem, "~", "|| ", " ||");


				InterfazConsola::dibujarArteASCII(nombreUSUARIO, InterfazConsola::colorVerde, 0, -5 * alto / 20, ancho, alto);
				InterfazConsola::dibujarArteASCII(idiomaUSUARIO, InterfazConsola::colorVerde, 0, -3 * alto / 20, ancho, alto);
				InterfazConsola::dibujarArteASCII(expUSUARIO, InterfazConsola::colorVerde, 0, 0, ancho, alto);

				InterfazConsola::dibujarArteASCII(medallaUNIDAD1_igl, [&]() {return PERSONA_actual->getMedallaU1INGLES() ? InterfazConsola::colorAzul : InterfazConsola::colorPlomo; }(), -3 * ancho / 40, 2 * alto / 20, ancho, alto);
				InterfazConsola::dibujarArteASCII(medallaUNIDAD2_igl, [&]() {return PERSONA_actual->getMedallaU2INGLES() ? InterfazConsola::colorAzul : InterfazConsola::colorPlomo; }(), 3 * ancho / 40, 2 * alto / 20, ancho, alto);

				InterfazConsola::dibujarArteASCII(medallaUNIDAD1_alem, [&]() {return PERSONA_actual->getMedallaU1ALEMAN() ? InterfazConsola::colorAzul : InterfazConsola::colorPlomo; }(), -3 * ancho / 40, 4 * alto / 20, ancho, alto);
				InterfazConsola::dibujarArteASCII(medallaUNIDAD2_alem, [&]() {return PERSONA_actual->getMedallaU2ALEMAN() ? InterfazConsola::colorAzul : InterfazConsola::colorPlomo; }(), 3 * ancho / 40, 4 * alto / 20, ancho, alto);


				//PERFIL
			}
			else if (indiceSeleccionado == 5)
			{

				vector<string> ESTAS_S_D_C_SESION = {
					" __ _____ _  __    __ __ __    _  _     _  __    __ __ _  _  _  _     __ __ _____ _    ",
					"|_ (_  | |_|(_    (_ |_ /__| ||_)/ \\   | \\|_    /  |_ |_)|_)|_||_)   (_ |_ (_  | / \\|\\|",
					"|____) | | |__)   __)|__\\_||_|| \\\\_/   |_/|__   \\__|__| \\| \\| || \\   __)|____)_|_\\_/| |"

				};
				vector<string> SI = {
				"-----   __ ___",
				"| 1 |  (_   | ",
				"-----  __) _|_",
				};
				vector<string> NO = {
				"-----       _ ",
				"| 2 |  |\\| / \\",
				"-----  | | \\_/"
				};
				InterfazConsola::dibujarArteASCII(ESTAS_S_D_C_SESION, InterfazConsola::colorVerde, 0, -alto / 10, ancho, alto);
				InterfazConsola::dibujarArteASCII(SI, InterfazConsola::colorVerde, -ancho / 20, +alto / 10, ancho, alto);
				InterfazConsola::dibujarArteASCII(NO, InterfazConsola::colorVerde, +ancho / 20, +alto / 10, ancho, alto);

				char opcionCerrar;
				while (true)
				{
					opcionCerrar = _getch();
					if (opcionCerrar == '1') {
						//GUARDAMOS EL PROGRESO AL CERRAR SESION 
						guardarPersonas();
						PERSONA_actual = nullptr; // Limpiamos la sesion actual
						return;
					}
					else if (opcionCerrar == '2' || opcionCerrar == ESC)
					{
						indiceSeleccionado = 1;

						Console::Clear();
						break;

					}
				}


			}

		}



	}