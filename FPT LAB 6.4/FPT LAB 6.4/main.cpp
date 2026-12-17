#include <iostream>
#include "Nyomtatok.h"

using namespace std;

int main()
{
	MultifunkcionalisNyomtato m("HP");

	m.nyomtat();            // meg ki van kapcsolva
	m.bekapcsol();          // egy Eszkoz van, igy mindket funkcio latja
	m.nyomtat();
	m.szkennel();
	m.masol();
	m.kikapcsol();
	m.masol();
	return 0;
}