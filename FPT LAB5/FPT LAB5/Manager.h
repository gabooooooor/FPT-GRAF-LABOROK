#ifndef MANAGER_H
#define MANAGER_H

#include <iostream>
#include "Alkalmazott.h"

class Manager : public Alkalmazott {
private:
	int beosztottak;
public:
	Manager(int beosztottak, int oraszam, double oraber);
	Manager(const Manager& m);
	~Manager();

	double getFizetes() const override;
	Manager& operator=(const Manager& m);
	friend std::ostream& operator<<(std::ostream& os, const Manager& m);
	friend std::istream& operator>>(std::istream& is, Manager& m);
};

#endif