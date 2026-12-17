#include <iostream>
#include <cmath>
#include "Pont2D.h"

using namespace std;

Pont2D::Pont2D(double x, double y):
	x(x), y(y){ }

Pont2D::Pont2D(const Pont2D& m):
	x(m.x), y(m.y){ }

Pont2D::~Pont2D(){}

double Pont2D::getX() const {
	return x;
}

double Pont2D::getY() const {
	return y;
}

Pont2D& Pont2D::operator=(const Pont2D& p) {
	if (this != &p)
	{
		this->x = p.x;
		this->y = p.y;
	}
	return *this;
}

double Pont2D::tavolsag(const Pont2D& m) const {
	return sqrt((x - m.x) * (x - m.x) + (y - m.y) * (y - m.y));
}

bool Pont2D::operator==(const Pont2D& m) const {
	return x == m.x && y == m.y;
}

bool Pont2D::operator!=(const Pont2D& m) const{
	return !(*this == m);
}

bool Pont2D::operator<(const Pont2D& m) const{
	return Pont2D().tavolsag(*this) < Pont2D().tavolsag(m);
}

bool Pont2D::operator<=(const Pont2D& m) const {
	return Pont2D().tavolsag(*this) <= Pont2D().tavolsag(m);
}

bool Pont2D::operator>(const Pont2D& m) const {
	return Pont2D().tavolsag(*this) > Pont2D().tavolsag(m);
}

bool Pont2D::operator>=(const Pont2D& m) const {
	return Pont2D().tavolsag(*this) >= Pont2D().tavolsag(m);
}

Pont2D Pont2D::operator+(const Pont2D& m) const {
	return Pont2D(x + m.x, y + m.y);
}

Pont2D Pont2D::operator-(const Pont2D& m) const {
	return Pont2D(x - m.x, y - m.y);
}

Pont2D Pont2D::operator*(const Pont2D& m) const {
	return Pont2D(x * m.x, y * m.y);
}

Pont2D Pont2D::operator/(const Pont2D& m) const {
	if (m.x == 0 || m.y == 0)
	{
		cout << "0-val nem lehet osztani" << endl;
		return Pont2D(0, 0);
	}
	return Pont2D(x / m.x, y / m.y);
}

Pont2D& Pont2D::operator+=(const Pont2D& m) {
	x += m.x;
	y += m.y;
	return *this;
}

Pont2D& Pont2D::operator-=(const Pont2D& m) {
	x -= m.x;
	y -= m.y;
	return *this;
}

Pont2D& Pont2D::operator*=(const Pont2D& m) {
	x *= m.x;
	y *= m.y;
	return *this;
}

Pont2D& Pont2D::operator/=(const Pont2D& m) {
	if (m.x == 0 || m.y == 0)
	{
		cout << "0-val nem lehet osztani" << endl;
		return *this;
	}
	x /= m.x;
	y /= m.y;
	return *this;
}

Pont2D& Pont2D::operator++() {
	x++;
	y++;
	return *this;
}

Pont2D Pont2D::operator++(int) {
	Pont2D regi(*this);
	x++;
	y++;
	return regi;
}

Pont2D& Pont2D::operator--() {
	x--;
	y--;
	return *this;
}

Pont2D Pont2D::operator--(int) {
	Pont2D regi(*this);
	x--;
	y--;
	return regi;
}

ostream& operator<<(ostream& os, const Pont2D& p) {
	os << "(" << p.x << ", " << p.y << ")";
	return os;
}

istream& operator>>(istream& is, Pont2D& p) {
	is >> p.x >> p.y;
	return is;
}