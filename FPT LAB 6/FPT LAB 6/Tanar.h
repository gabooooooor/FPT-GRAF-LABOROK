#ifndef TANAR_H
#define TANAR_H

#include <string>
#include "Szemely.h"

class Tanar : public Szemely {
private:
	std::string email;
	std::string tantargy;
public:
	Tanar(const std::string& cnp, const std::string& nev, const std::string& email, const std::string& tantargy) :
		Szemely(cnp, nev), email(email), tantargy(tantargy) {
	}

	std::string getTantargy() const { return tantargy; }

	std::string reszletek() const override {
		return getNev() + " tanar ur/no email cime " + email + " es a " + tantargy + " tanitja";
	}
};

#endif