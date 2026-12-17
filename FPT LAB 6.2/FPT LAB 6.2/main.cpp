#include <iostream>
#include "Haromszogek.h"

using namespace std;

int main()
{
	Haromszog h(3, 4, 5);
	Derekszoguharomszog d(3, 4);
	Egyenloszaru e(5, 6);
	DerekszoguEgyenloszaru de(1);
	Egyenlooldalu eo(2);

	cout << "Haromszog:               K = " << h.kerulet() << ", T = " << h.terulet() << endl;
	cout << "Derekszogu:              K = " << d.kerulet() << ", T = " << d.terulet() << endl;
	cout << "Egyenloszaru:            K = " << e.kerulet() << ", T = " << e.terulet() << endl;
	cout << "Derekszogu egyenloszaru: K = " << de.kerulet() << ", T = " << de.terulet() << endl;
	cout << "Egyenloldalu:            K = " << eo.kerulet() << ", T = " << eo.terulet() << endl;

	Haromszog* p = &de;               // ososztaly-mutato, a felulirt terulet hivodik
	cout << "Mutatoval: T = " << p->terulet() << endl;
	return 0;
}