#pragma once
#include <vector>

using namespace std;
class Progreso {
private:
	vector < vector<bool >> matriz;
public:
	Progreso();
	bool getValor(int idioma, int index);
	void setValor(int idioma, int index, bool val);
	vector<vector<bool>>& getMatriz();
};
