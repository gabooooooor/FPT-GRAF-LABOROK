#include <iostream>
#include "Alkalmazott.h"

using namespace std;

Alkalmazott::Alkalmazott(int oraszam, double oraber) :
	oraszam(oraszam), oraber(oraber) {}

Alkalmazott::Alkalmazott(const Alkalmazott& masik) :
	oraszam(masik.oraszam), oraber(masik.oraber) {}

Alkalmazott::~Alkalmazott() {}

double Alkalmazott::getFizetes() const {
	return oraber * oraszam;
}

double Alkalmazott::getOraber() const {
	return oraber;
}

int Alkalmazott::getOraszam() const {
	return oraszam;
}

Alkalmazott& Alkalmazott::operator=(const Alkalmazott& masik) {
	if (this != &masik)
	{
		this->oraber = masik.oraber;
		this->oraszam = masik.oraszam;
	}
	return *this;
}

ostream& operator<<(ostream& os, const Alkalmazott& a) {
	os<< "Oraszam: " << a.oraszam << ", Oraber: " << a.oraber;
	return os;
}

istream& operator>>(istream& is, Alkalmazott& a) {
	is >> a.oraszam >> a.oraber;
	return is;
}