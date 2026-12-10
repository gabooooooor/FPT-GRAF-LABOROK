#include <iostream>
#include <cmath>
#include "Komplex.h"

using namespace std;

Komplex::Komplex(double re, double im) :
	re(re), im(im) {
}

Komplex::Komplex(const Komplex& param) :
	re(param.re), im(param.im) {
}

Komplex::~Komplex() {
}

double Komplex::getRe() const {
	return this->re;
}

double Komplex::getIm() const {
	return this->im;
}

void Komplex::setRe(double re) {
	this->re = re;
}

void Komplex::setIm(double im) {
	this->im = im;
}

void Komplex::print() const {
	if (this->im >= 0)
		cout << this->re << " + " << this->im << "i" << endl;
	else
		cout << this->re << " - " << -this->im << "i" << endl;
}

Komplex Komplex::osszeadas(const Komplex& masik) const {
	return Komplex(this->re + masik.re, this->im + masik.im);
}

Komplex Komplex::kivonas(const Komplex& masik) const {
	return Komplex(this->re - masik.re, this->im - masik.im);
}

Komplex Komplex::szorzas(const Komplex& masik) const {
	return Komplex(this->re * masik.re - this->im * masik.im,
		this->re * masik.im + this->im * masik.re);
}

Komplex Komplex::osztas(const Komplex& masik) const {
	double nevezo = masik.re * masik.re + masik.im * masik.im;
	if (nevezo == 0) {
		cout << "0-val nem lehet osztani!" << endl;
		return Komplex(0, 0);
	}
	return Komplex((this->re * masik.re + this->im * masik.im) / nevezo,
		(this->im * masik.re - this->re * masik.im) / nevezo);
}

bool Komplex::egyenlo(const Komplex& masik) const {
	return (this->re == masik.re && this->im == masik.im);
}

// |z| = gyök(re^2 + im^2)
double modulus(const Komplex& k) {
	return sqrt(k.re * k.re + k.im * k.im);
}

// a konjugált: re - im*i
Komplex konjugalt(const Komplex& k) {
	return Komplex(k.re, -k.im);
}

Komplex operator+(const Komplex& a, const Komplex& b) {
	return a.osszeadas(b);
}

Komplex operator-(const Komplex& a, const Komplex& b) {
	return a.kivonas(b);
}

Komplex operator*(const Komplex& a, const Komplex& b) {
	return a.szorzas(b);
}

Komplex operator/(const Komplex& a, const Komplex& b) {
	if (b.egyenlo(Komplex(0, 0))) {
		cout << "0-val nem lehet osztani!" << endl;
		return Komplex(0, 0);
	}
	return a.osztas(b);
}

Komplex& Komplex::operator+=(const Komplex& b) {
	*this = *this + b;
	return *this;
}

Komplex& Komplex::operator-=(const Komplex& b) {
	*this = *this - b;
	return *this;
}

Komplex& Komplex::operator*=(const Komplex& b) {
	*this = *this * b;
	return *this;
}

Komplex& Komplex::operator/=(const Komplex& b) {
	if (b.egyenlo(Komplex(0, 0))) {
		cout << "0-val nem lehet osztani!" << endl;
		return *this;
	}
	*this = *this / b;
	return *this;
}

bool operator==(const Komplex& a, const Komplex& b) {
	return a.egyenlo(b);
}

bool operator!=(const Komplex& a, const Komplex& b) {
	return !(a == b);
}

bool operator<(const Komplex& a, const Komplex& b) {
	return ::modulus(a) < ::modulus(b);
}

bool operator>(const Komplex& a, const Komplex& b) {
	return ::modulus(a) > ::modulus(b);
}

bool operator<=(const Komplex& a, const Komplex& b) {
	return !(a > b);
}

bool operator>=(const Komplex& a, const Komplex& b) {
	return !(a < b);
}

Komplex& Komplex::operator=(const Komplex& masik) {
	if (this != &masik) {
		this->re = masik.re;
		this->im = masik.im;
	}
	return *this;
}

Komplex& Komplex::operator++() {
	this->re++;
	return *this;
}

Komplex Komplex::operator++(int) {
	Komplex temp(*this);
	this->re++;
	return temp;
}

Komplex& Komplex::operator--() {
	this->re--;
	return *this;
}

Komplex Komplex::operator--(int) {
	Komplex temp(*this);
	this->re--;
	return temp;
}

ostream& operator<<(ostream& os, const Komplex& k) {
	if (k.im >= 0)
		os << k.re << " + " << k.im << "i";
	else
		os << k.re << " - " << -k.im << "i";
	return os;
}

istream& operator>>(istream& is, Komplex& k) {
	double r, i;
	char elojel, ic;
	is >> r >> elojel >> i >> ic;
	if ((elojel != '+' && elojel != '-') || ic != 'i') {
		is.setstate(ios::failbit);
		return is;
	}
	if (elojel == '-') i = -i;
	k = Komplex(r, i);
	return is;
}

Komplex::operator double() const {
	return ::modulus(*this);
}