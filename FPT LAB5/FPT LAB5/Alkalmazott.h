#ifndef ALKALMAZOTT_H
#define ALKALMAZOTT_H

#include <iostream>

class Alkalmazott {
private:
	int oraszam;
	double oraber;
public:
	Alkalmazott(int oraszam = 0, double oraber = 5.5);
	Alkalmazott(const Alkalmazott&);
	virtual ~Alkalmazott();

	virtual double getFizetes() const;
	double getOraber() const;
	int getOraszam() const;

	Alkalmazott& operator=(const Alkalmazott& masik);
	friend std::ostream& operator<<(std::ostream& os, const Alkalmazott& a);
	friend std::istream& operator>>(std::istream& is, Alkalmazott& a);
};

#endif