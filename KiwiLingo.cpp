#include "pch.h"
#include <iostream>
#include <conio.h>
#include <vector>
#include <string>
#include <cstdlib>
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

	// Método de Ordenamiento Burbuja usando Lambdas
	void ordenar(function<bool(T, T)> criterio) {
		if (lon < 2) return; // No hay nada que ordenar

		bool intercambiado;
		do {
			intercambiado = false;
			Nodo* actual = ini;

			while (actual->sig != nullptr) {
				// Evaluamos si deben intercambiarse según la regla (lambda)
				if (criterio(actual->elemento, actual->sig->elemento)) {
					// Intercambio de datos (más fácil que intercambiar punteros)
					T temp = actual->elemento;
					actual->elemento = actual->sig->elemento;
					actual->sig->elemento = temp;
					intercambiado = true;
				}
				actual = actual->sig;
			}
		} while (intercambiado);
	}

	// Método para obtener el ranking numérico (índice + 1)
	int obtenerPuesto(T elementoABuscar) {
		int puesto = 1;
		Nodo* aux = ini;
		while (aux != nullptr) {
			// Comparamos directamente los punteros. Si son el mismo objeto en memoria, es este.
			if (aux->elemento == elementoABuscar) {
				return puesto;
			}
			aux = aux->sig;
			puesto++;
		}
		return -1; // Por si ocurre un error y no está en la lista
	}

};

class Persona {
private:
	string nombre_usuario;
	string contrasena;
	int experiencia;
	int monedaKiwi;
	int energia;
	vector < vector<bool >> progreso = {
		// esta llevando el curso[0][0] / completo el curso[0][1] / Unidad_1_activo[0][2]/ Unidad_2_activo[0][3] / Leccion_1_activo [0][4]/ Leccion_2_activo[0][5]
		/*Ingles*/	{false, false, false, false, false, false},
		// esta llevando el curso[1][0] / completo el curso[1][1] / Unidad_1_activo[1][2]/ Unidad_2_activo[1][3] / Leccion_1_activo [1][4]/ Leccion_2_activo[1][5]
		/*Aleman*/	{false, false, false, false, false, false}
	};
public:
	
	Persona(string nombre_usuario, string contrasena) {
		this->nombre_usuario = nombre_usuario;
		this->contrasena = contrasena;
		this->experiencia = 0;
		this->monedaKiwi = 5;
		this->energia = 15;
	}
	string getNombreUsuario() { return nombre_usuario; }
	string getIdiomas() { 
		if (progreso[0][0] && progreso[1][0])
		{
			return "Ingles / Aleman";
		}
		if (progreso[0][0])
		{
			return "Ingles";
		}
		if (progreso[1][0])
		{
			return "Aleman";
		}
		
	
	}
	string getContrasena() { return contrasena; }
	int getExperiencia() { return experiencia; }
	int getMonedaKiwi() { return monedaKiwi; }
	int getEnergia() { return energia; }
	
	void setAgregarExperiencia(int exp) { experiencia += exp; }
	void setAgregarMonedaKiwi(int moneda) { monedaKiwi += moneda; }
	void setActivarIngles() {
		progreso[0][0] = true;
	}
	void setActivarAleman() {
		progreso[1][0] = true;
	}
	void setCompletarCursoIngles() {
		progreso[0][1] = true;
	}
	void setCompletarCursoAleman() {
		progreso[1][1] = true;
	}
	void setActivarUnidadInglesPorNumero(int unidad_numero) {
		if (unidad_numero == 1) {
			progreso[0][2] = true;
		}
		else if (unidad_numero == 2) {
			progreso[0][3] = true;
		}
	}
	void setActivarUnidadAlemanPorNumero(int unidad_numero) {
		if (unidad_numero == 1) {
			progreso[1][2] = true;
		}
		else if (unidad_numero == 2) {
			progreso[1][3] = true;
		}
	}
	void setActivarLeccionInglesPorNumero(int leccion_numero) {
		if (leccion_numero == 1) {
			progreso[0][4] = true;
		}
		else if (leccion_numero == 2) {
			progreso[0][5] = true;
		}
	}
	void setActivarLeccionAlemanPorNumero(int leccion_numero) {
		if (leccion_numero == 1) {
			progreso[1][4] = true;
		}
		else if (leccion_numero == 2) {
			progreso[1][5] = true;
		}
	}
	void setEnergiaInfinita() { energia = 9999; }

	bool getInglesActivo_o_no() { return progreso[0][0]; }
	bool getAlemanActivo_o_no() { return progreso[1][0]; }
	bool getSe_completoCursoIngles_o_no() { return progreso[0][1]; }
	bool getSe_completoCursoAleman_o_no() { return progreso[1][1]; }
	bool getUnidadInglesActivo_o_no(int unidad_numero) {
		if (unidad_numero == 1) {
			return progreso[0][2];
		}
		else if (unidad_numero == 2) {
			return progreso[0][3];
		}
		return false; // Si el número de unidad no es válido, devolvemos false
	}
	bool getUnidadAlemanActivo_o_no(int unidad_numero) {
		if (unidad_numero == 1) {
			return progreso[1][2];
		}
		else if (unidad_numero == 2) {
			return progreso[1][3];
		}
		return false; // Si el número de unidad no es válido, devolvemos false
	}
	bool getLeccionInglesActivo_o_no(int leccion_numero) {
		if (leccion_numero == 1) {
			return progreso[0][4];
		}
		else if (leccion_numero == 2) {
			return progreso[0][5];
		}
		return false; // Si el número de lección no es válido, devolvemos false
	}
	bool getLeccionAlemanActivo_o_no(int leccion_numero) {
		if (leccion_numero == 1) {
			return progreso[1][4];
		}
		else if (leccion_numero == 2) {
			return progreso[1][5];
		}
		return false; // Si el número de lección no es válido, devolvemos false
	}

};


ListaDoble<Persona*> PERSONAS_lista;
Persona* PERSONA_actual = nullptr;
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

void escribirCentrado(string texto, int anchoPantalla, int altoPantalla,float proporcionY, int ajusteY = 0) {
	

	// Centramos perfectamente restando la mitad de la longitud del texto
	int posX = (anchoPantalla / 2) - (texto.length() / 2);
	int posY = altoPantalla * proporcionY + ajusteY;

	gotoxy(posX, posY);
	cout << texto;
}

void escribirEnPantalla(string texto, int anchoPantalla, int altoPantalla, float proporcionX, float proporcionY, int ajusteY = 0) {
	

	// Calculamos las posiciones usando la proporción de la pantalla
	int posX = anchoPantalla * proporcionX;
	int posY = altoPantalla * proporcionY + ajusteY;

	gotoxy(posX, posY);
	cout << texto;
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
	// 1. Calculas el tamaño UNA SOLA VEZ al entrar a la pantalla
	int anchoPantalla = getConsoleWidth();
	int altoPantalla = getConsoleHeight();
	do {
		Console::Clear();
		escribirEnPantalla("INGRESE SU NOMBRE DE USUARIO: ", anchoPantalla, altoPantalla,0.45f, 0.1,0);
		string usuario;
		cin >> usuario;

		// 1. Guardamos el puntero al puntero sin desreferenciar aún
		Persona** resultadoBusqueda = PERSONAS_lista.buscar([&](Persona* persona) {
			return persona->getNombreUsuario() == usuario;
			});

		// 2. Verificamos si encontró algo
		if (resultadoBusqueda != nullptr) {
			Persona* temp = *resultadoBusqueda; // Ahora sí es seguro extraer a la Persona

			while (true) {
				escribirEnPantalla("INGRESE SU CONTRASENA: ", anchoPantalla, altoPantalla, 0.45f, 0.1f, 1);
				string contrasena;
				cin >> contrasena;
				if (temp->getContrasena() == contrasena) {
					PERSONA_actual = temp; // Asignamos la Persona encontrada a la variable global
					return true; // Éxito
				}
				else {
					escribirEnPantalla("Contraseña incorrecta.", anchoPantalla, altoPantalla, 0.45f, 0.1f, 2);
					escribirEnPantalla("[1]Inténtalo de nuevo.", anchoPantalla, altoPantalla, 0.45f, 0.1f, 3);
					escribirEnPantalla("[0]SALIR.", anchoPantalla, altoPantalla, 0.45f, 0.1f, 4);
					
					if (_getch() == '0') return false;
					else
					{
						escribirEnPantalla("                       ", anchoPantalla, altoPantalla, 0.45f, 0.1f, 2);
						escribirEnPantalla("                        ", anchoPantalla, altoPantalla, 0.45f, 0.1f, 3);
						escribirEnPantalla("          ", anchoPantalla, altoPantalla, 0.45f, 0.1f, 4);
					}
				}
			}
		}
		else {
			escribirEnPantalla("Usuario no encontrado.", anchoPantalla, altoPantalla, 0.45f, 0.1f, 1);
			escribirEnPantalla("[1]Inténtalo de nuevo.", anchoPantalla, altoPantalla, 0.45f, 0.1f, 2);
			escribirEnPantalla("[0]SALIR.", anchoPantalla, altoPantalla, 0.45f, 0.1f, 3);
			
			if (_getch() == '0') return false;
			else
			{
				escribirEnPantalla("                       ", anchoPantalla, altoPantalla, 0.45f, 0.1f, 1);
				escribirEnPantalla("                       ", anchoPantalla, altoPantalla, 0.45f, 0.1f, 2);
				escribirEnPantalla("           ", anchoPantalla, altoPantalla, 0.45f, 0.1f, 3);
			}
		}
	} while (true);
}

void inyectarUsuariosPruebsa() {

	vector<string> usuariosBase = {
				"NEYER",
		"JUAN",
		"MARIA",
		"SATO",
		"PEPE",
		"ANITA",
		"CARLOS",
		"LAURA",
		"JULIAN",
		"SOFIA",
		"MATHEO",
		"ROBERTO"
	};
	
	for (uint i = 0; i < 10; i++)
	{
		

		
		Persona* nuevaPersona = new Persona(usuariosBase[(rand() % (usuariosBase.size() - 1 - 0 + 1))], "12345");

		nuevaPersona->setActivarIngles();
		nuevaPersona->setActivarUnidadInglesPorNumero(1);
		nuevaPersona->setActivarLeccionInglesPorNumero(1);
		nuevaPersona->setActivarAleman();
		nuevaPersona->setActivarUnidadAlemanPorNumero(1);
		nuevaPersona->setActivarLeccionAlemanPorNumero(1);
		nuevaPersona->setAgregarExperiencia(10*i);

		PERSONAS_lista.agregaFinal(nuevaPersona);
	}

	
}

bool registrarse() {
	// 1. Calculas el tamaño UNA SOLA VEZ al entrar a la pantalla
	int anchoPantalla = getConsoleWidth();
	int altoPantalla = getConsoleHeight();
	Console::Clear();
	escribirCentrado("CREE SU NOMBRE DE USUARIO: ", anchoPantalla, altoPantalla, 0.1f,0);
	string usuario;
	getline(cin>>ws, usuario);
	
	escribirCentrado("CREE SU CONTRASEÑA: ", anchoPantalla, altoPantalla, 0.1f, 1);
	string contrasena;
	getline(cin>>ws,contrasena);
	int opcion;
	do
	{
		escribirCentrado("ELIJA EL IDIOMA QUE VA A APRENDER ", anchoPantalla, altoPantalla, 0.1f, 2);
		escribirEnPantalla("[1] INGLES", anchoPantalla, altoPantalla,0.4f, 0.1f, 3);
		escribirEnPantalla("[2] ALEMAN", anchoPantalla, altoPantalla, 0.4f, 0.1f, 4);
		escribirEnPantalla("[3] INGLES Y ALEMAN ", anchoPantalla, altoPantalla, 0.4f, 0.1f, 5);
		escribirEnPantalla("Opcion: ", anchoPantalla, altoPantalla, 0.4f, 0.1f, 6);
		cin >> opcion;
	} while (opcion < 1 || opcion >3);
	
	Persona* nuevaPersona = new Persona(usuario, contrasena);
	if (opcion == 1)
	{
		nuevaPersona->setActivarIngles();
		nuevaPersona->setActivarUnidadInglesPorNumero(1);
		nuevaPersona->setActivarLeccionInglesPorNumero(1);
	}
	else if (opcion == 2)
	{
		nuevaPersona->setActivarAleman();
		nuevaPersona->setActivarUnidadAlemanPorNumero(1);
		nuevaPersona->setActivarLeccionAlemanPorNumero(1);
	}
	else
	{
		nuevaPersona->setActivarIngles();
		nuevaPersona->setActivarUnidadInglesPorNumero(1);
		nuevaPersona->setActivarLeccionInglesPorNumero(1);
		nuevaPersona->setActivarAleman();
		nuevaPersona->setActivarUnidadAlemanPorNumero(1);
		nuevaPersona->setActivarLeccionAlemanPorNumero(1);
	}
	PERSONAS_lista.agregaFinal(nuevaPersona);
	escribirCentrado("¡Registro exitoso! ", anchoPantalla, altoPantalla, 0.1f, 7);
	escribirCentrado(usuario + " Por tu registro ganaste 5 monedas kiwis!!", anchoPantalla, altoPantalla, 0.1f, 8);
	escribirCentrado(" Lo necesitarás luego", anchoPantalla, altoPantalla, 0.1f, 9);
	escribirCentrado(" ", anchoPantalla, altoPantalla, 0.1f, 10);
	system("pause");
	PERSONA_actual = nuevaPersona; // Iniciamos sesión automáticamente con el nuevo usuario
	return true; // Simulamos que el registro fue exitoso
}

void menu_Principal() {
	Console::Clear();
	// 1. Obtenemos las medidas reales de la pantalla actual
	int ancho = getConsoleWidth();
	int alto = getConsoleHeight();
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

		dibujarArteASCII(Energia_user, colorVerde, 0, -18 * alto / 40);
		dibujarArteASCII(energia_cantidad_marco, colorVerde, 2 * ancho / 40, -18 * alto / 40);

		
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
					if (indiceSeleccionado==2)
					{
						
						// 1. Para ordenar a los usuarios de MAYOR a MENOR experiencia:
						PERSONAS_lista.ordenar([](Persona* a, Persona* b) {
							return a->getExperiencia() < b->getExperiencia(); // Cambia el < para invertir orden
							});
					}
					
					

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
			
			

			dibujarArteASCII(RANKING_TOP_5, colorVerde, 0, -14 * alto / 40);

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
					}

					escribirEnPantalla("TOP <[ " + to_string(i + 1) + " ]> : " + actual->getNombreUsuario(), ancho, alto, 0.45f, i * 0.1f + 0.25f, 0);
					escribirEnPantalla("EXP : " + to_string(actual->getExperiencia()), ancho, alto, 0.45f, i * 0.1f + 0.25f, 1);
					escribirEnPantalla("IDIOMA: " + actual->getIdiomas(), ancho, alto, 0.45f, i * 0.1f + 0.25f, 2);
				}
			}

			// 2. Si no está en el Top 5, lo mostramos abajo
			if (!dentroDelTop && PERSONA_actual != nullptr)
			{
				int miPuesto = PERSONAS_lista.obtenerPuesto(PERSONA_actual);

				if (miPuesto != -1) {
					// Dibujamos un separador para que se note que saltamos lugares en el ranking
					escribirEnPantalla("-------------------------------------------------", ancho, alto, 0.35f, 5 * 0.1f + 0.25f, 0);

					// Dibujamos la posición actual del usuario (usamos el índice 6 para bajar más en la Y)
					escribirEnPantalla("TU PUESTO <[ " + to_string(miPuesto) + " ]> : " + PERSONA_actual->getNombreUsuario(), ancho, alto, 0.45f, 6 * 0.1f + 0.25f, 0);
					escribirEnPantalla("EXP : " + to_string(PERSONA_actual->getExperiencia()), ancho, alto, 0.45f, 6 * 0.1f + 0.25f, 1);
					escribirEnPantalla("IDIOMA: " + PERSONA_actual->getIdiomas(), ancho, alto, 0.45f, 6 * 0.1f + 0.25f, 2);
				}
			}



		}
		else if (indiceSeleccionado == 3)
		{
			vector<string> KIWIS_user;
			string cantidad_KIWIS = "KIWIS: 5";

			devolverVectorConMarco(KIWIS_user, cantidad_KIWIS, "-", "| ", " |");
			dibujarArteASCII(KIWIS_user, colorVerde, dibujarOrigenX(KIWIS_user) + 5, dibujarOrigenY(KIWIS_user) + 6);
	
			
			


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
	
	inyectarUsuariosPruebsa();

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
