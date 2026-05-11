#include "pch.h"
#include "InterfazConsola.h"

string InterfazConsola::colorVerde = "\x1b[38;2;88;204;2m";
string InterfazConsola::colorRosa = "\x1b[38;2;255;105;180m";
string InterfazConsola::colorAzul = "\x1b[38;2;70;130;180m";
string InterfazConsola::colorAmarillo = "\x1b[38;2;215;219;75m";
string InterfazConsola::colorRojo = "\x1b[38;2;255;0;0m";
string InterfazConsola::colorPlomo = "\x1b[38;2;77;77;77m";
string InterfazConsola::colorVerdeAgua = "\x1b[38;2;63;217;181m";
string InterfazConsola::colorReset = "\x1b[0m";
string InterfazConsola::textoNegrita = "\x1b[1m";
string InterfazConsola::textoSubrayado = "\x1b[4m";
string InterfazConsola::textoParpadeo = "\x1b[5m";


string InterfazConsola::colorMorado = "\x1b[38;2;180;80;255m";
string InterfazConsola::colorCian = "\x1b[38;2;0;255;255m";
string InterfazConsola::colorNaranja = "\x1b[38;2;255;150;40m";


// ---> ¡AGREGA ESTAS 3 LÍNEAS PARA SOLUCIONAR EL ERROR! <---
const string InterfazConsola::tNegrita = "\x1b[1m";
const string InterfazConsola::tSubrayado = "\x1b[4m";
const string InterfazConsola::tParpadeo = "\x1b[5m";

void InterfazConsola::gotoxy(short x, short y) {
	COORD pos = { x, y };
	SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), pos);
}

int InterfazConsola::getConsoleWidth() {
	CONSOLE_SCREEN_BUFFER_INFO csbi;
	GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi);
	return csbi.srWindow.Right - csbi.srWindow.Left + 1;
}

int InterfazConsola::getConsoleHeight() {
	CONSOLE_SCREEN_BUFFER_INFO csbi;
	GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi);
	return csbi.srWindow.Bottom - csbi.srWindow.Top + 1;
}

void InterfazConsola::escribirCentrado(string texto, int anchoPantalla, int altoPantalla, float proporcionY, int ajusteY, string color) {

	int posX = (anchoPantalla / 2) - (texto.length() / 2);
	int posY = altoPantalla * proporcionY + ajusteY;

	gotoxy(posX, posY);
	cout << color << texto << colorReset;
}

void InterfazConsola::escribirEnPantalla(string texto, int anchoPantalla, int altoPantalla, float proporcionX, float proporcionY, int ajusteY, string color) {
	int posX = anchoPantalla * proporcionX;
	int posY = static_cast<int>(altoPantalla * proporcionY) + ajusteY;

	gotoxy(posX, posY);
	cout << color << texto << colorReset;
}

// Función para configurar la consola antes de dibujar
void InterfazConsola::ConfigurarConsola() {

	HWND consoleWindow = GetConsoleWindow();

	ShowWindow(consoleWindow, SW_MAXIMIZE);
	HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

	// ---> MAGIA AQUÍ: Forzamos la consola a leer caracteres especiales UTF-8 <---
	SetConsoleOutputCP(CP_UTF8);

	CONSOLE_FONT_INFOEX cfi = { 0 };
	cfi.cbSize = sizeof(cfi);
	cfi.nFont = 0;
	cfi.dwFontSize.X = 0;
	cfi.dwFontSize.Y = 16;
	cfi.FontFamily = FF_DONTCARE;
	cfi.FontWeight = FW_NORMAL;
	wcscpy_s(cfi.FaceName, L"Consolas");
	SetCurrentConsoleFontEx(hConsole, FALSE, &cfi);
	Sleep(100);
	CONSOLE_SCREEN_BUFFER_INFO csbi;
	GetConsoleScreenBufferInfo(hConsole, &csbi);
	COORD newSize = { 0, 0 };
	newSize.X = csbi.srWindow.Right - csbi.srWindow.Left + 1;
	newSize.Y = csbi.srWindow.Bottom - csbi.srWindow.Top + 1;
	SetConsoleScreenBufferSize(hConsole, newSize);
	HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
	DWORD dwMode = 0;
	GetConsoleMode(hOut, &dwMode);
	dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
	SetConsoleMode(hOut, dwMode);
}
void InterfazConsola::dibujarArteASCII(const vector<string>& arte, string color, int offsetX, int offsetY, int ancho, int alto) {
	for (size_t i = 0; i < arte.size(); i++)
	{
		// Calculamos la posición dinámica
		int posX = (ancho - arte[i].length()) / 2 + offsetX;
		int posY = (alto / 2) - (arte.size() / 2) + i + offsetY;

		gotoxy(posX, posY);

		cout << color << arte[i] << colorReset;
	}
};