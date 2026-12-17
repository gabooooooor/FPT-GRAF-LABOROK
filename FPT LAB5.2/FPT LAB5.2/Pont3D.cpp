#include <iostream>
#include "Pont2D.h"
#include "Pont3D.h"

using namespace std;

Pont3D::Pont3D(double x, double y, double z) :
	Pont2D(x,y), z(z){ }

Pont3D::Pont3D(const Pont3D& m) :
	Pont2D(m), z(m.z) { }

Pont3D::~Pont3D(){}

Pont3D& Pont3D::operator=(const Pont3D& m) {
	if (this != &m)
	{
		Pont2D::operator=(m);
		z = m.z;
	}
	return *this;
}

double Pont3D::getZ() const {
	return z;
}

double Pont3D::tavolsag(const Pont3D& m) const {
	double d2 = Pont2D::tavolsag(m);       // a 2D tavolsag (x, y)
	return sqrt(d2 * d2 + (z - m.z) * (z - m.z));
}

bool Pont3D::operator==(const Pont3D& m) const {
	return Pont2D::operator==(m) && z == m.z;
}

bool Pont3D::operator!=(const Pont3D& m) const {
	return !(*this == m);
}

bool Pont3D::operator<(const Pont3D& m) const {
	return Pont3D().tavolsag(*this) < Pont3D().tavolsag(m);
}

bool Pont3D::operator<=(const Pont3D& m) const {
	return Pont3D().tavolsag(*this) <= Pont3D().tavolsag(m);
}

bool Pont3D::operator>(const Pont3D& m) const {
	return Pont3D().tavolsag(*this) > Pont3D().tavolsag(m);
}

bool Pont3D::operator>=(const Pont3D& m) const {
	return Pont3D().tavolsag(*this) >= Pont3D().tavolsag(m);
}

Pont3D Pont3D::operator+(const Pont3D& m) const {
	Pont2D s = Pont2D::operator+(m);
	return Pont3D(s.getX(), s.getY(), z + m.z);
}

Pont3D Pont3D::operator-(const Pont3D& m) const {
	Pont2D s = Pont2D::operator-(m);
	return Pont3D(s.getX(), s.getY(), z - m.z);
}

Pont3D Pont3D::operator*(const Pont3D& m) const {
	Pont2D s = Pont2D::operator*(m);
	return Pont3D(s.getX(), s.getY(), z * m.z);
}

Pont3D Pont3D::operator/(const Pont3D& m) const {
	if (m.getX() == 0 || m.getY() == 0 || m.z == 0)
	{
		cout << "0-val nem lehet osztani" << endl;
		return Pont3D(0, 0, 0);
	}
	Pont2D s = Pont2D::operator/(m);
	return Pont3D(s.getX(), s.getY(), z / m.z);
}

Pont3D& Pont3D::operator+=(const Pont3D& m) {
	Pont2D::operator+=(m);
	z += m.z;
	return *this;
}

Pont3D& Pont3D::operator-=(const Pont3D& m) {
	Pont2D::operator-=(m);
	z -= m.z;
	return *this;
}

Pont3D& Pont3D::operator*=(const Pont3D& m) {
	Pont2D::operator*=(m);
	z *= m.z;
	return *this;
}

Pont3D& Pont3D::operator/=(const Pont3D& m) {
	if (m.getX() == 0 || m.getY() == 0 || m.z == 0)
	{
		cout << "0-val nem lehet osztani" << endl;
		return *this;
	}
	Pont2D::operator/=(m);
	z /= m.z;
	return *this;
}

Pont3D& Pont3D::operator++() {
	Pont2D::operator++();
	z++;
	return *this;
}

Pont3D Pont3D::operator++(int) {
	Pont3D regi(*this);
	++(*this);
	return regi;
}

Pont3D& Pont3D::operator--() {
	Pont2D::operator--();
	z--;
	return *this;
}

Pont3D Pont3D::operator--(int) {
	Pont3D regi(*this);
	--(*this);
	return regi;
}

ostream& operator<<(ostream& os, const Pont3D& p) {
	os << static_cast<const Pont2D&>(p) << " z: " << p.z;
	return os;
}

istream& operator>>(istream& is, Pont3D& p) {
	is >> static_cast<Pont2D&>(p);
	is >> p.z;
	return is;
}