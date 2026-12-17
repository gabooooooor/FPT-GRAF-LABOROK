#include <iostream>
#include "Allatok.h"

using namespace std;

int main()
{
	Kacsacsouemlos k("kacsacsoru emlos", 5, 45.5, 600);

	cout << "Faj: " << k.getFaj() << endl;
	cout << "Eletkor: " << k.getEletkor() << endl;
	cout << "Hossz: " << k.getHossz() << endl;
	cout << "Tollak szama: " << k.getTollakSzama() << endl;

	k.setFaj("csoros kacsacsoru emlos");
	k.setEletkor(6);
	k.setHossz(50);
	k.setTollakSzama(650);

	cout << "Modositas utan: " << k.getFaj() << ", " << k.getEletkor() << " eves, "
		<< k.getHossz() << " cm, " << k.getTollakSzama() << " toll" << endl;

	k.szul();
	k.repul();
	k.heterotrof();
	k.ketelt();
	return 0;
}