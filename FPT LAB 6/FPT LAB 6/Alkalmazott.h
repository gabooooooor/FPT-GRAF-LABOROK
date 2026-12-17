#ifndef ALKALMAZOTT_H
#define ALKALMAZOTT_H

#include <string>
#include "Szemely.h"

class Alkalmazott : public Szemely {
private:
	std::string email;
	std::string reszleg;
public:
	Alkalmazott(const std::string& cnp, const std::string& nev, const std::string& email, const std::string& reszleg) :
		Szemely(cnp, nev), email(email), reszleg(reszleg) {
	}

	std::string getReszleg() const { return reszleg; }

	std::string reszletek() const override {
		return getNev() + " alkalmazott a " + reszleg + " reszlegen dolgozik";
	}
};

#endif