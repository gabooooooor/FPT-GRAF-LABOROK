#ifndef SZEMELY_H
#define SZEMELY_H

#include <string>

class Szemely {
private:
	std::string cnp;
	std::string nev;
public:
	Szemely(const std::string& cnp = "", const std::string& nev = "") :
		cnp(cnp), nev(nev) {
	}
	virtual ~Szemely() {}

	std::string getCnp() const { return cnp; }
	std::string getNev() const { return nev; }

	virtual std::string reszletek() const = 0;
};

#endif