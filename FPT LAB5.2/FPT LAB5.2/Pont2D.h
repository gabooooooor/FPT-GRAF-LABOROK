#ifndef PONT2D_H
#define PONT2D_H

#include <iostream>

class Pont2D {
private:
	double x, y;
public:
	Pont2D(double x = 0, double y = 0);
	Pont2D(const Pont2D& m);
	virtual ~Pont2D();
	Pont2D& operator=(const Pont2D& p);

	double getX() const;
	double getY() const;

	double tavolsag(const Pont2D& m) const;
	
	bool operator==(const Pont2D& m) const;
	bool operator!=(const Pont2D& m)const;
	bool operator<(const Pont2D& m)const;
	bool operator<=(const Pont2D& m)const;
	bool operator>(const Pont2D& m)const;
	bool operator>=(const Pont2D& m)const;

	Pont2D operator+(const Pont2D& m) const;
	Pont2D operator-(const Pont2D& m) const;
	Pont2D operator*(const Pont2D& m) const;
	Pont2D operator/(const Pont2D& m) const;

	Pont2D& operator+=(const Pont2D& m);
	Pont2D& operator-=(const Pont2D& m);
	Pont2D& operator*=(const Pont2D& m);
	Pont2D& operator/=(const Pont2D& m);

	Pont2D& operator++();       // prefix
	Pont2D operator++(int);     // postfix
	Pont2D& operator--();
	Pont2D operator--(int);

	friend std::ostream& operator<<(std::ostream& os, const Pont2D& p);
	friend std::istream& operator>>(std::istream& is, Pont2D& p);
};

#endif