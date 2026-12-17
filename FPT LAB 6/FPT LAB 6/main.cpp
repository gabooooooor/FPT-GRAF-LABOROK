#include <iostream>
#include "Diak.h"
#include "Tanar.h"
#include "Alkalmazott.h"

using namespace std;

int main()
{
	Diak d("5010101123456", "Kiss Peter", "kiss.peter@mail.com", 9);
	Tanar t("1800202123456", "Nagy Anna", "nagy.anna@mail.com", "matematika");
	Alkalmazott a("1900303123456", "Szabo Janos", "szabo.janos@mail.com", "IT");

	cout << d.reszletek() << endl;
	cout << t.reszletek() << endl;
	cout << a.reszletek() << endl;

	Szemely* p = &d;                  // ososztaly-mutato, a Diak valtozata hivodik
	cout << p->reszletek() << endl;
	cout << "Jegy: " << d.getJegy() << endl;
	return 0;
}