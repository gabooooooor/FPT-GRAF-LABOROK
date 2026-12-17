#ifndef DIAK_H
#define DIAK_H

#include <string>
#include "Szemely.h"

class Diak : public Szemely {
private:
	std::string email;
	int jegy;
public:
	Diak(const std::string& cnp, const std::string& nev, const std::string& email, int jegy) :
		Szemely(cnp, nev), email(email), jegy(jegy) {
	}

	int getJegy() const { return jegy; }

	std::string reszletek() const override {
		return getNev() + " diaknak a jegye " + std::to_string(jegy);
	}
};

#endif