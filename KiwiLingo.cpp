#include "pch.h"
#include <iostream>
#include <conio.h>
#include <vector>
#include <windows.h>
#include <functional> 

// Le decimos explícitamente a Visual Studio que enlace la librería de interfaz de usuario
#pragma comment(lib, "user32.lib")

using namespace System;
using namespace std;

const int ARRIBA = 72;
const int ABAJO = 80;
const int ENTER = 13;
const int ESC = 27;
const int IZQUIERDA = 75;
const int DERECHA = 77;

typedef unsigned int uint; // Para mantener la nomenclatura que prefieres

template <class T>
class ListaDoble {
private:
	// 1. EL NODO (Doble Enlace)
	struct Nodo {
		T elemento;
		Nodo* sig; // Puntero al siguiente
		Nodo* ant; // Puntero al anterior

		// Constructor del nodo
		Nodo(T e, Nodo* s = nullptr, Nodo* a = nullptr) : elemento(e), sig(s), ant(a) {}
	};

	Nodo* ini; // Apunta al primer elemento
	Nodo* fin; // Apunta al último elemento (Permite inserción O(1))
	uint lon;  // Cantidad de elementos

public:
	// 2. CONSTRUCTOR Y DESTRUCTOR
	ListaDoble() : ini(nullptr), fin(nullptr), lon(0) {}

	~ListaDoble() {
		Nodo* aux = ini;
		while (aux != nullptr) {
			Nodo* temp = aux;
			aux = aux->sig;
			delete temp;
		}
	}

	// 3. MÉTODOS BÁSICOS
	uint longitud() { return lon; }
	bool esVacia() { return lon == 0; }

	// 4. INSERCIÓN OPTIMIZADA O(1)
	void agregaFinal(T elem) {
		Nodo* nuevo = new Nodo(elem);
		if (esVacia()) {
			ini = fin = nuevo; // El primero es también el último
		}
		else {
			fin->sig = nuevo;  // El antiguo último apunta al nuevo
			nuevo->ant = fin;  // El nuevo apunta hacia atrás al antiguo último
			fin = nuevo;       // El nuevo se convierte en el fin oficial
		}
		lon++;
	}

	// 5. OBTENCIÓN CON SEGURIDAD Y OPTIMIZACIÓN O(n/2)
	T* obtenerPos(uint pos) {
		if (pos >= lon) {
			return nullptr; // Si piden algo fuera de límite, devolvemos "nada"
		}

		Nodo* aux;
		if (pos > lon / 2) {
			aux = fin;
			for (uint i = lon - 1; i > pos; i--) aux = aux->ant;
		}
		else {
			aux = ini;
			for (uint i = 0; i < pos; i++) aux = aux->sig;
		}

		return &(aux->elemento); // Devolvemos la dirección de memoria
	}

	// 6. ELIMINACIÓN QUIRÚRGICA (Crucial para listas dobles)
	void eliminarPos(uint pos) {
		if (pos >= lon) return;

		Nodo* aux = ini;

		// Si es el único elemento
		if (lon == 1) {
			ini = fin = nullptr;
		}
		// Si eliminamos el primero
		else if (pos == 0) {
			ini = ini->sig;
			ini->ant = nullptr;
		}
		// Si eliminamos el último
		else if (pos == lon - 1) {
			aux = fin;
			fin = fin->ant;
			fin->sig = nullptr;
		}
		// Si eliminamos uno en el medio
		else {
			for (uint i = 0; i < pos; i++) aux = aux->sig;
			aux->ant->sig = aux->sig; // El anterior salta al siguiente
			aux->sig->ant = aux->ant; // El siguiente salta al anterior
		}

		delete aux;
		lon--;
	}

	// 7. INTEGRACIÓN CON LAMBDAS (Requisito de Rúbrica)
	// Busca y retorna un puntero al elemento que cumpla la condición. Si no existe, retorna nullptr.
	T* buscar(function<bool(T)> criterio) {
		Nodo* aux = ini;
		while (aux != nullptr) {
			if (criterio(aux->elemento)) {
				return &(aux->elemento);
			}
			aux = aux->sig;
		}
		return nullptr;
	}

	// ==========================================================
	// 8. CLASE ITERADOR ANIDADA 
	// Esto permite usar ciclos \'for (auto i : miLista)\'
	// ==========================================================
	class Iterador {
	private:
		Nodo* actual;
	public:
		Iterador(Nodo* nodo) : actual(nodo) {}

		// Sobrecarga del operador ++ (Avanzar)
		Iterador& operator++() {
			if (actual) actual = actual->sig;
			return *this;
		}

		// Sobrecarga del operador * (Obtener valor)
		T& operator*() { return actual->elemento; }

		// Sobrecarga del operador != (Comparar fin)
		bool operator!=(const Iterador& otro) const { return actual != otro.actual; }
	};

	// Métodos para que el Iterador sepa dónde empezar y terminar
	Iterador begin() { return Iterador(ini); }
	Iterador end() { return Iterador(nullptr); }
};


// =============================
//COLORES
string colorVerde = "\x1b[38;2;88;204;2m";
string colorRosa = "\x1b[38;2;255;105;180m";
string colorAzul = "\x1b[38;2;70;130;180m";
string colorAmarillo = "\x1b[38;2;255;255;0m";
string colorRojo = "\x1b[38;2;255;0;0m";
// Definimos el código para resetear el color al final
string colorReset = "\x1b[0m";
// =============================
void gotoxy(short x, short y) {
	COORD pos = { x, y };
	SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), pos);
}

int getConsoleWidth() {
	CONSOLE_SCREEN_BUFFER_INFO csbi;
	GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi);
	return csbi.srWindow.Right - csbi.srWindow.Left + 1;
}

int getConsoleHeight() {
	CONSOLE_SCREEN_BUFFER_INFO csbi;
	GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi);
	return csbi.srWindow.Bottom - csbi.srWindow.Top + 1;
}

// Función para configurar la consola antes de dibujar
static void ConfigurarConsola() {
	// 1. Obtener el manejador de la ventana de la consola
	HWND consoleWindow = GetConsoleWindow();

	// 2. Maximizar la ventana automáticamente
	ShowWindow(consoleWindow, SW_MAXIMIZE);

	// 3. Obtener el manejador de salida estándar
	HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

	// 4. Configurar la fuente (Evita distorsiones en diferentes PCs)
	// SOLUCIÓN A LA ADVERTENCIA: Inicializamos la estructura con {0}
	CONSOLE_FONT_INFOEX cfi = { 0 };
	cfi.cbSize = sizeof(cfi);
	cfi.nFont = 0;
	cfi.dwFontSize.X = 0;                   // Ancho (0 = auto)
	cfi.dwFontSize.Y = 16;                  // Alto de la fuente
	cfi.FontFamily = FF_DONTCARE;
	cfi.FontWeight = FW_NORMAL;
	wcscpy_s(cfi.FaceName, L"Consolas");    // \'Consolas\' es la mejor fuente para ASCII Art
	SetCurrentConsoleFontEx(hConsole, FALSE, &cfi);

	// 5. Ajustar el Buffer para que no haya scroll vertical u horizontal
	Sleep(100);

	CONSOLE_SCREEN_BUFFER_INFO csbi;
	GetConsoleScreenBufferInfo(hConsole, &csbi);

	// SOLUCIÓN A LA ADVERTENCIA: Inicializamos COORD con ceros
	COORD newSize = { 0, 0 };
	newSize.X = csbi.srWindow.Right - csbi.srWindow.Left + 1;
	newSize.Y = csbi.srWindow.Bottom - csbi.srWindow.Top + 1;

	// Forzamos el buffer al tamaño de la pantalla maximizada
	SetConsoleScreenBufferSize(hConsole, newSize);
	// para el color, habilitamos el procesamiento de secuencias ANSI (para usar códigos de color en el futuro)
	HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
	DWORD dwMode = 0;
	GetConsoleMode(hOut, &dwMode);
	dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING; // Habilita secuencias ANSI
	SetConsoleMode(hOut, dwMode);
}
static void DibujarLogoInicial() {
	cout << endl << "                                                                                                                                                                                              ";
	cout << endl << "                                                                                                                                                                                              ";
	cout << endl << "                                                                                                                                                                                              ";
	cout << endl << "                                                                                                                                                                                              ";
	cout << endl << "                                                                                                                                                                  %                           ";
	cout << endl << "                                                                                                                                :-:.                        ==    .     @@:                   ";
	cout << endl << "                                                                                                                   .+*########*******########**-        =*             @@@   @@               ";
	cout << endl << "                                                                                                              +**##**-                        +*###*+     .    .-=-    @@   @@*               ";
	cout << endl << "                                                                                                          **#**+         -+++++++++++++++=         =*****    ==:@@.=.   @   @@                ";
	cout << endl << "                                                                                                       ****.      =++++++==------------===++++++=    ..=-=+* =-@@@-==           -@-           ";
	cout << endl << "                                                                                                    ****     -++++==---------------------------==+-%=  +#* *  ==.:==                          ";
	cout << endl << "                                                                                                 :***     ++++=-----------::..........:----------=:#%   .@   .= ..     @#                     ";
	cout << endl << "                                                                                               +**+    +++=--====-----::. *@@@@@@@@@@@%...:-----===:.####-=*               @=@@@@@@           ";
	cout << endl << "                                                                                             ***-   -*+==----=  =---::.@@@   -::--:::-- @@..::---  =------==+*-     @#     @%#####@           ";
	cout << endl << "                                                                                           +**+   =+==-------====-::.@@  --======---===-- %@:::-====-----:--==.-*  @-      @@@@@@@@           ";
	cout << endl << "                                                                                ++        *++   ++==-------------:.+@  -=====..-====-===:==.@@.:---=.*---*#:=+..++*.                          ";
	cout << endl << "                                                                                        *+*   =+==----=++==-----::@@ -====:.=====--===-.=     @::----:**-- ==+.:=-==+   -@@@     -            ";
	cout << endl << "                                                                                       *++   +==------=  ==-----::@ ==-==.-=     .=-...=  +@@  @.:-------==..+=--:=--:##    :   -==           ";
	cout << endl << "                                                                                     =+*   ++=--------=   =----- @.:==-=.-=   @@   ==-:=. @@@  @  .     ..:- ---#-= # --   ***                ";
	cout << endl << "                                                                          +         +++   +==---------=+=+=----:.@ ==--=.=.    @@@ .=: .- @@@@@@@@@@@@@@@@@@@=--..:.--:.=#  =+*               ";
	cout << endl << "                                                                                   +++   +=--------------------:%@ =---=.-=  @@@@@  =.@@@                      @@@:.::-=-==   +*              ";
	cout << endl << "                                                                                  +++   +=---=++=--------------:@@ =-=-==.=   @@@-  .@   :=@@@@#*-@@@@@@@@@@@@@@@@-@@@.::=+=   +*       +=:   ";
	cout << endl << "                                                                                 +++   +=---=+..++=----------::.@@ -----=.==       =@@@#..  -@@@@ :....  ...-@@:. .  @@@:-=+=  .++      -=    ";
	cout << endl << "                                                                                =++   +=-----.:-. =----------:@@.@*----===:.-=====:--:@@@@@@=-:%%.---:. @@=.- --- @@=. .:--==+  -++           ";
	cout << endl << "                                                                                ++   +=-----+ . .+=-------::. @....@@@--:--==========--:-:--:--@@:::..@@=  ##@+#% : .@@ :----+.  +++          ";
	cout << endl << "                                                                               ++   +=------=++++=------::.@@@@+@+....%@@@------:::::::::--=@@@..@  @=@--  ##--#  #  #+@ :---=+   ++          ";
	cout << endl << "                                                                              =+*  ==---------------::.:-@@..@....##-......@@@@@@@@@@@@@@@#.....@@ @@   -@@@@--@@@@@-   @.:---=+   ++         ";
	cout << endl << "                                                                              ++   +=--------==-::..--@@-..=:@@@+...:--==+.................-=:#.:@ @.####@ @@.-@@=-@@@@@@@.----+   ++.        ";
	cout << endl << "                                                                             =+*  ==--------=:..-@@@@-...#=+@  -@@@+#-..::::-==+=+======:::::...%@:@ . ..@:@@  ##@-####. @ ----=+   ++        ";
	cout << endl << "                                                                             ++   +=---------: @@.  ..-:#+@@ ------@@@@##*=....:::::::....-=*-@@@  @@@@##@-@@  ##@-...@@.@.-----+   ++        ";
	cout << endl << "                                                                             ++   +-----------@:@-. @-:*-#@ -@.=----:--@@@@@@%#########@@@@@@.@-#@%@ - -==---------+%=  @-:-----=+  +++       ";
	cout << endl << "                                                                            ==+  ==----------.@@-@.  ##.@@ -@ -==--=------:---+#%@%@%#-@.=-+..#@:@:@@ =@@  ##@-#.####@.+@ :------+   ++       ";
	cout << endl << "                                                                            ++=  +=----------:.@@@@# @@-@. @ -======-==---------------:@.::::: @:@:-#@.@@  =#@-######@@@.:-------+   ++       ";
	cout << endl << "                                                                            ++   +------------:.@@@%--. @#@ -=-======--:@%---===----=--@-:+@@@.@:@:---@@--@@@*:*-=+-@@ ::--------=-  ++       ";
	cout << endl << "                                                                            ++   +-------------:...:::.:@ :-==-=-----:-@@:-==---=-==--:@%%#    @-@:=+---*@@@@..@@@@ .::--===-----==  ++-      ";
	cout << endl << "                                                                            ++   +------=++=-------:: @@ ===--=-------@@:-=----=-------@   .:-.@@@:+++=--:::-*@...::---=++ +==---=+  ++=      ";
	cout << endl << "                                                                            ++   +------=  =-------:#@ ------------:@@*--------=--===-:@@@@@@@@+@=:::::---*@@*.:-------=     =---=+  +==      ";
	cout << endl << "                                                                            ++   +------=++=-------:@#----------:@@@:=--=-----==---==-%@:@-#@-@-@@@@@@@@@@  .::--------=++ +==---=+  ++:      ";
	cout << endl << "                                                                            ++   +-----------------: @@@@@@@@@@@@::-------------------------:--@ ... .....:-----===------===-----+:  ++       ";
	cout << endl << "                                                                            +=+  +=-----------------::. . @=:::--+=--------=-==------------%=#@ :--------------=+==+=------------+   ++       ";
	cout << endl << "                                                                            ==+  ==------------=====-----:.@@---=+*@@#----------=-------%%--@@.:---------------=    =-----------=+  :++       ";
	cout << endl << "                                                                             ++   +------------=   =------:. @@-----=%@@@@---------@@@#---@@..:---======-------=+-=+=-----------=+  +++       ";
	cout << endl << "                                                                             ++:  +=-----------==++=--------:: @@@@@-*+++##==+%@@@*-:::@@@ .::---=--..:---------====------------+   ++        ";
	cout << endl << "                                                                             .+#  :+--------------------=+==--::. %@--+++=--@:----:@@@@@ ::------=.#. %+-=---------------------=+  =+*        ";
	cout << endl << "                                                                              *+   +=--------------------  #:----:.#@-:::-@@@@@@@@:::-@::--------=.@  .#-=---------------------+   ++         ";
	cout << endl << "                                                                        .      ++   +----------=========*@@#=+++++--.@@@@@+------@@@@#---=++++++++-*@@%-=++++=======----------=+  =+*         ";
	cout << endl << "                                                                               @=+  +=---------.   .:::: @: :.    .: -@ @.   .:. -@.@    .:.      :..# --:::::::    ---------=+   ++          ";
	cout << endl << "                                                                                ++   -----***#+==#.      @@   . .:    @.@@@@-    .@.@@@@        .   @@.          #+*%####*=---   *++          ";
	cout << endl << "                                                                                -+* =#++-=*   #++%%@%@=.            @@.......@@ @@.......@@                 -%@###@......-#*=*@ -=+           ";
	cout << endl << "                                                                                 =#+=---+@   **@:  :-++****#@@+@@@@@##@@@@@@@%%%%@@@@@@@@##@@@@@@@@@-=@**#%%#*==%..........*--+*#@            ";
	cout << endl << "                                                                                  ==-=-=+          +@   %@#=-::::::::::::::::::::::::::::::::::::::::-=+##...-*=:.:.@##%*.:.%=--*             ";
	cout << endl << "                                                                                  =+--+@       =@%*%   -:  -+++@#+--=+*+-::==-==---=------=++=--=*%*+=#.......++-.:.#--=%.-.-=--*             ";
	cout << endl << "                                                                                  *+-=#   -@   +--*-   @:  -#%   -*+@  %+@@==+**+---=*%@**% -#+-#...##.:.-@@@@@%%...*##*%.-.*=--*             ";
	cout << endl << "                                                                                  -*=*-   =*   @=-=   %%-  =@    -+*   #   -#...*=--+-...@....#+%.:.*%.-.@+.....-@..........*=-+@             ";
	cout << endl << "                                                                                   %=-=*#*+*:   #@   -==-  #     =@   -@   +*.=.#-=-=+.-.@ .:...@-:..@.:.%*- -.:.@%-..... #++--=-      :      ";
	cout << endl << "                                                                                   -==---==+#  .+    %=#-     @  -   -#%   @=.-.#----%.-.@%.-.....::.@-...=@@@.:.:=*##%##*+---=@              ";
	cout << endl << "                                                                                    ##+===--=##+-*  %+-+-    @*     %#*=   @-.-.#--=:@.-.#@.-.@...-:.-##........-**+*+*=-====+#               ";
	cout << endl << "                                                                                     .@+---=*  %*%%@#==+=   #+#    -+=*-   %-.-.@###+@.-.@*.:.%+%..:..*+#%%-=@%%##- =  +=-=+*@                ";
	cout << endl << "                                                                                       =++-* - @ @ - %**#*#+=-%-  -#=--   -*-.-:.....@.:.++-...++*#..++-=++#**-== % *:  ==+@                  ";
	cout << endl << "                                                                                         *%*###--@-      -%%%##*##*=--+@ -@*@........*-..@=#@@%*--=***-++*.- @@   -@#**##%                    ";
	cout << endl << "                                                                                            -%*+=-=# = +#   -  *--*=+#*#%#+==***+*+*+=+#*+++=+ ###-@- +*    .  -=*=++#%.                      ";
	cout << endl << "                                                                                               .@**#***+=@ - @ -  *% %  ---* %=@#@@%@#@ =--  % -- @@ : #+-@##*++*##@                          ";
	cout << endl << "                                                                                                   -*##*++=*=*=#  #* - %  @ @ @   -  :   *@  *      =#%+==+*##%@                              ";
	cout << endl << "                                                                                                        -%%*##+**+==+*++*-#:  @:%:- # - .%#=#+*##*++++**#@-                                   ";
	cout << endl << "                                                                                                              .+@######*#+++*++==+******=-++#**###%@-                                         ";
	cout << endl << "                                                                                                                        :-@%#+*#****++*%@@-.                                                  ";
	cout << endl << "                                                                                                                                                                                              ";
}


void menuInicial(int& opcion) {
	Console::Clear();
	// 1. Obtenemos las medidas reales de la pantalla actual
	int ancho = getConsoleWidth();
	int alto = getConsoleHeight();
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

	auto dibujarArteASCII = [&](const vector<string>& arte, string color, int offsetX, int offsetY) {
		for (size_t i = 0; i < arte.size(); i++)
		{
			// Calculamos la posición dinámica
			int posX = (ancho - arte[i].length()) / 2 + offsetX;
			int posY = (alto / 2) - (arte.size() / 2) + i + offsetY;

			gotoxy(posX, posY);
			// Tip: Quitamos el \'endl\' al final. Con gotoxy no es necesario y puede romper el formato.
			cout << color << arte[i] << colorReset;
		}
		};

	dibujarArteASCII(INICIAR_SESION, colorVerde, 0, -10);
	dibujarArteASCII(REGISTRARSE, "", 0, 0);
	dibujarArteASCII(SALIR, "", 0, 10);

	while (true)
	{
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

					// Aquí pones tu lógica para subir en el menú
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

					// Aquí pones tu lógica para bajar en el menú
					if (indiceSeleccion >= 3)
					{
						indiceSeleccion = 1; // Si estamos en la opción 3, vamos a la 1
					}
					else
					{
						indiceSeleccion++; // Si estamos en la opción 1 o 2, subimos uno
					}
				}

				if (indiceSeleccion == 1)
				{
					dibujarArteASCII(INICIAR_SESION, colorVerde, 0, -10);
					dibujarArteASCII(REGISTRARSE, "", 0, 0);
					dibujarArteASCII(SALIR, "", 0, 10);
				}
				else if (indiceSeleccion == 2)
				{
					dibujarArteASCII(INICIAR_SESION, "", 0, -10);
					dibujarArteASCII(REGISTRARSE, colorVerde, 0, 0);
					dibujarArteASCII(SALIR, "", 0, 10);
				}
				else if (indiceSeleccion == 3)
				{
					dibujarArteASCII(INICIAR_SESION, "", 0, -10);
					dibujarArteASCII(REGISTRARSE, "", 0, 0);
					dibujarArteASCII(SALIR, colorVerde, 0, 10);
				}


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
			}
		}
	}

}

bool iniciar_sesion() {
	Console::Clear();
	cout << "INGRESE SU NOMBRE DE USUARIO: ";
	string usuario;
	cin >> usuario;
	cout << "INGRESE SU CONTRASEÑA: ";
	string contrasena;
	cin >> contrasena;

	// Busca aqui dentro de la lista si el usuario existe y si la contraseña es correcta. Por ahora, simulamos que siempre es correcto.


	return true; // Simulamos que el inicio de sesión fue exitoso
}

bool registrarse() {
	Console::Clear();
	cout << "CREE SU NOMBRE DE USUARIO: ";
	string usuario;
	cin >> usuario;

	cout << "CREE SU CONTRASEÑA: ";
	string contrasena;
	cin >> contrasena;

	//Aqui agregamos al usuario a la lista de usuarios registrados.
	return true; // Simulamos que el registro fue exitoso
}

void menu_Principal() {
	Console::Clear();
	// 1. Obtenemos las medidas reales de la pantalla actual
	int ancho = getConsoleWidth();
	int alto = getConsoleHeight();
	int indiceSeleccionado = 1; // Para saber qué opción está seleccionada (1 = Iniciar Sesión, 2 = Registrarse, 3 = Salir)
	int indiceBuscar = 1;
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

	vector<string> USUARIO;
	string marco;
	string nombreUsuario = "USUARIO: ELEM NEYER MORALES PENADILLO PENADILLO PENADILLO"; // aqui se define el nobre de usuario
	for (int i = 0; i < nombreUsuario.size()+4; i++)
	{
		marco += "-";
	}
	USUARIO.push_back(marco);
	USUARIO.push_back("| " + nombreUsuario + " |");
	USUARIO.push_back(marco);

	//lambdas para dibujar el arte ascii, calcular origen y devolver vector con marco
	auto dibujarArteASCII = [&](const vector<string>& arte, string color, int offsetX, int offsetY) {
		for (size_t i = 0; i < arte.size(); i++)
		{
			// Calculamos la posición dinámica
			int posX = (ancho - arte[i].length()) / 2 + offsetX;
			int posY = (alto / 2) - (arte.size() / 2) + i + offsetY;

			gotoxy(posX, posY);
			// Tip: Quitamos el \'endl\' al final. Con gotoxy no es necesario y puede romper el formato.
			cout << color << arte[i] << colorReset;
		}
		};
	auto dibujarOrigenX = [&](const vector<string>& arte) {
		return  -((ancho - arte[0].length()) / 2);
		};
	auto dibujarOrigenY = [&](const vector<string>& arte) {
		return  -((alto / 2) - (arte.size() / 2));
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
		dibujarArteASCII(APRENDER, [&]() { return (indiceBuscar == 1 && indiceSeleccionado != 1) ? colorRosa : (indiceSeleccionado == 1) ? colorVerde: ""; }(), -4 * ancho / 10, 9 * alto / 20);
		dibujarArteASCII(RANKING, [&]() { return (indiceBuscar == 2 && indiceSeleccionado !=2) ? colorRosa : (indiceSeleccionado == 2) ? colorVerde: ""; }(), -2 * ancho / 10, 9 * alto / 20);
		dibujarArteASCII(TIENDA, [&]() { return (indiceBuscar == 3 && indiceSeleccionado !=3) ? colorRosa : (indiceSeleccionado == 3) ? colorVerde: ""; }(), -ancho / 20, 9 * alto / 20);
		dibujarArteASCII(PERFIL, [&]() { return (indiceBuscar == 4 && indiceSeleccionado !=4) ? colorRosa : (indiceSeleccionado == 4) ? colorVerde: ""; }(), 2 * ancho / 20, 9 * alto / 20);
		dibujarArteASCII(CERRAR_SESION, [&]() { return (indiceBuscar == 5 && indiceSeleccionado != 5) ? colorRosa : (indiceSeleccionado == 5) ? colorVerde: ""; }(), ancho / 3, 9 * alto / 20);
		dibujarArteASCII(LOGO, colorVerde, 2 * ancho / 6, -9*alto/20);
		dibujarArteASCII(USUARIO, colorVerde, dibujarOrigenX(USUARIO) + 5, dibujarOrigenY(USUARIO) + 2);


		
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
					

				}
				else if (tecla == ESC)
				{
					break;
					//salir
				}
			}
		}
		// pantalla funcionamiento pestañas
		if (indiceSeleccionado == 1)
		{
			
		}
		else if (indiceSeleccionado == 2)
		{
			// RANKING
		}
		else if (indiceSeleccionado == 3)
		{
			vector<string> KIWIS_user;
			string cantidad_KIWIS = "KIWIS: 5";

			devolverVectorConMarco(KIWIS_user, cantidad_KIWIS, "-", "| ", " |");
			dibujarArteASCII(KIWIS_user, colorVerde, dibujarOrigenX(KIWIS_user) + 5, dibujarOrigenY(KIWIS_user) + 6);
	
			vector<string> energia_cantidad_marco;
			string cantidad_Energia = "ENERGIA: 3";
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

			dibujarArteASCII(Energia_user, colorVerde, 0 , -18 * alto / 40);
			dibujarArteASCII(energia_cantidad_marco, colorVerde, 2*ancho/40 , -18 * alto / 40);
			


			vector<string> TIENDA_Energia_Item = {
						"=====================================================================",
						"||        |                                                         ||",
						"||      \\ | /     ___ _     ___ __  __ ___ _____  _    ____   ___   ||",
						"||       \\*/     |_ _| |   |_ _|  \\/  |_ _|_   _|/ \\  |  _ \\ / _ \\  ||",
						"||    --**O**--   | || |    | || |\\/| || |  | | / _ \\ | | | | | | | ||",
						"||       /*\\      | || |___ | || |  | || |  | |/ ___ \\| |_| | |_| | ||",
						"||      / | \\    |___|_____|___|_|  |_|___| |_/_/   \\_\\____/ \\___/  ||",
						"||        |	                                                     ||",
						"||                  [8] PARA COMPRAR                                ||",
						"====================================================================="

			};


			dibujarArteASCII(TIENDA_Energia_Item, colorVerde, 0, 0);
			

			// TIENDA
		}
		else if (indiceSeleccionado == 4)
		{

			

			vector<string> nombreUSUARIO;
			string nombreUsuario = "USUARIO: ELEM NEYER MORALES PENADILLO PENADILLO PENADILLO"; // aqui se define el nobre de usuario
			devolverVectorConMarco(nombreUSUARIO, nombreUsuario,"=", "|| "," ||");
			
			vector<string> idiomaUSUARIO;
			string nombreIdioma = "IDIOMA: INGLES Y ALEMAN"; // aqui se define el nobre de usuario
			devolverVectorConMarco(idiomaUSUARIO, nombreIdioma, "=", "|| ", " ||");

			vector<string> expUSUARIO;
			string cantidadExp = "EXP: +100"; // aqui se define el nobre de usuario
			devolverVectorConMarco(expUSUARIO, cantidadExp, "=", "|| ", " ||");

			vector<string> medallaUNIDAD1;
			string medalla1U= "___/<^ MEDALLA U1 ^>\___"; // aqui se define el nobre de usuario
			devolverVectorConMarco(medallaUNIDAD1, medalla1U, "~", "|| ", " ||");
			
			vector<string> medallaUNIDAD2;
			string medalla2U= "___/<^ MEDALLA U2 ^>\___"; // aqui se define el nobre de usuario
			devolverVectorConMarco(medallaUNIDAD2, medalla2U, "~", "|| ", " ||");


			dibujarArteASCII(nombreUSUARIO, colorVerde, 0, -5*alto/20);
			dibujarArteASCII(idiomaUSUARIO, colorVerde, 0, -3 * alto / 20);
			dibujarArteASCII(expUSUARIO, colorVerde, 0, 0);

			dibujarArteASCII(medallaUNIDAD1, colorVerde, -3*ancho/40, 2 * alto / 20);
			dibujarArteASCII(medallaUNIDAD2, colorVerde, 3 * ancho / 40, 2 * alto / 20);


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
			dibujarArteASCII(ESTAS_S_D_C_SESION, colorVerde,0 , -alto/10);
			dibujarArteASCII(SI, colorVerde,-ancho/20 , +alto/10);
			dibujarArteASCII(NO, colorVerde, +ancho / 20, +alto / 10);

			char opcionCerrar;
			while (true)
			{
				opcionCerrar = _getch();
				if (opcionCerrar == '1') {
					// guardar progreso de usuario,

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

int main()
{

	Console::CursorVisible = false;
	// Llamar a la configuración ANTES de cualquier cout
	ConfigurarConsola();

	// Limpiar pantalla por si la reconfiguración dejó algún rastro
	system("cls");

	DibujarLogoInicial();
	Sleep(3000);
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
			exit(0);

		}
		if (acceder_menu_principal)
		{
			menu_Principal();
			acceder_menu_principal = false; // Reiniciamos la variable para que no entre al menú principal sin pasar por el login/registro
			opcion = 1; // Reiniciamos la opción para que siempre seleccione "Iniciar Sesión" al volver al menú inicial
		}

	}



	return 0;
}
