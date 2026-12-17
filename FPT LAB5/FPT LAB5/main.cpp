#include <iostream>
#include "Alkalmazott.h"
#include "Manager.h"

using namespace std;

int main()
{
	
	//1 Feladat
	Alkalmazott a(15, 4.2), b(20), c;
	cout << "Elso alkalmazott orabere: " << a.getOraber() << endl;
	cout << "Elso alkalmazott fizetese: " << a.getFizetes() << endl;
	cout << "Masodik alkalmazott orabere: " << b.getOraber() << endl;
	cout << "Masodik alkalmazott fizetese: " << b.getFizetes() << endl;
	cout << endl;
	cout << "Add meg az oraszamot es orabert: "; cin >> c;
	cout << c;
	cout << endl << endl;
	Manager m(3, 10, 20);
	cout << "Manager orabere: " << m.getOraber() << endl << "Manager fizetese: " << m.getFizetes() << endl;
	Alkalmazott& r = m;
	cout << r.getFizetes() << endl;   // 300, nem 200
	cout << m << endl;                // oraszam, oraber, beosztottak
	Manager m2(1, 1, 1);
	m2 = m;
	cout << m2 << endl;               // ugyanaz, mint m
}