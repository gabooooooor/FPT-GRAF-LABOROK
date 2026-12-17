#ifndef PONT3D_H
#define PONT3D_H

#include <iostream>
#include "Pont2D.h"

class Pont3D : public Pont2D {
private:
	double z;
public:
	Pont3D(double x = 0, double y = 0, double z = 0);
	Pont3D(const Pont3D& m);
	~Pont3D();
	Pont3D& operator=(const Pont3D& m);

	double getZ() const;
	double tavolsag(const Pont3D& m) const;

	bool operator==(const Pont3D& m) const;
	bool operator!=(const Pont3D& m) const;
	bool operator<(const Pont3D& m) const;
	bool operator<=(const Pont3D& m) const;
	bool operator>(const Pont3D& m) const;
	bool operator>=(const Pont3D& m) const;

	Pont3D operator+(const Pont3D& m) const;
	Pont3D operator-(const Pont3D& m) const;
	Pont3D operator*(const Pont3D& m) const;
	Pont3D operator/(const Pont3D& m) const;

	Pont3D& operator+=(const Pont3D& m);
	Pont3D& operator-=(const Pont3D& m);
	Pont3D& operator*=(const Pont3D& m);
	Pont3D& operator/=(const Pont3D& m);

	Pont3D& operator++();
	Pont3D operator++(int);
	Pont3D& operator--();
	Pont3D operator--(int);

	friend std::ostream& operator<<(std::ostream& os, const Pont3D& p);
	friend std::istream& operator>>(std::istream& is, Pont3D& p);
};

#endif