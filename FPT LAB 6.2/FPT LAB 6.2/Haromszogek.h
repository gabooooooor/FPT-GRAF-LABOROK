#ifndef HAROMSZOGEK_H
#define HAROMSZOGEK_H

#include <cmath>

class Haromszog {
private:
	double a, b, c;
public:
	Haromszog(double a, double b, double c) : a(a), b(b), c(c) {}
	virtual ~Haromszog() {}

	double getA() const { return a; }
	double getB() const { return b; }
	double getC() const { return c; }

	virtual double kerulet() const { return a + b + c; }
	virtual double terulet() const {              // Heron-kepletet hasznalja
		double s = kerulet() / 2;
		return std::sqrt(s * (s - a) * (s - b) * (s - c));
	}
};

class Derekszoguharomszog : public virtual Haromszog {
public:
	Derekszoguharomszog(double befogo1, double befogo2) :
		Haromszog(befogo1, befogo2, std::sqrt(befogo1* befogo1 + befogo2 * befogo2)) {
	}

	double terulet() const override { return getA() * getB() / 2; }
};

class Egyenloszaru : public virtual Haromszog {
public:
	Egyenloszaru(double szar, double alap) : Haromszog(szar, szar, alap) {}
};

class DerekszoguEgyenloszaru : public Derekszoguharomszog, public Egyenloszaru {
public:
	DerekszoguEgyenloszaru(double befogo) :
		Haromszog(befogo, befogo, befogo* std::sqrt(2.0)),
		Derekszoguharomszog(befogo, befogo),
		Egyenloszaru(befogo, befogo* std::sqrt(2.0)) {
	}

	double terulet() const override { return getA() * getB() / 2; }
};

class Egyenlooldalu : public Egyenloszaru {
public:
	Egyenlooldalu(double a) : Haromszog(a, a, a), Egyenloszaru(a, a) {}
};

#endif