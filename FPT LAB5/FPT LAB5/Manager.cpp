#include <iostream>
#include "Manager.h"

using namespace std;

Manager::Manager(int beosztottak, int oraszam, double oraber):
	Alkalmazott(oraszam, oraber), beosztottak(beosztottak){ }

Manager::Manager(const Manager& m):
	Alkalmazott(m), beosztottak(m.beosztottak){ }

Manager::~Manager(){}

double Manager::getFizetes() const{
	return Alkalmazott::getFizetes() * 1.5;
}

Manager& Manager::operator=(const Manager& m) {
	if (this != &m) {
		Alkalmazott::operator=(m);
		beosztottak = m.beosztottak;
	}
	return *this;
}

ostream& operator<<(ostream& os, const Manager& m) {
	os << static_cast < const Alkalmazott& > (m)<< 
		", Beosztottak szama: "<< m.beosztottak;
	return os;
}

istream& operator>>(istream& is, Manager& m) {
	is >> static_cast<Alkalmazott&>(m) >> m.beosztottak;
	return is;
}