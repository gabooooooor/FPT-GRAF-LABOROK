#ifndef MATRIX_H_INCLUDED
#define MATRIX_H_INCLUDED
#include <iostream>

class Matrix {
private:
	int sSz;
	int oSz;
	double** elemek;
public:
	Matrix(int sSz = 1, int oSz = 1);
	Matrix(const Matrix& param);
	~Matrix();
	int getSorSzam() const;
	int getOszlopSzam() const;
	void setElem(int sor, int oszlop, double ertek);
	void setSorSzam(int sSz);
	void setOszlopSzam(int oSz);
	void print() const;

	//Matrix operator+(const Matrix& masik) const;
	//Matrix operator-(const Matrix& masik) const;
	//Matrix operator*(const Matrix& masik) const;
	//Matrix operator/(const Matrix& masik) const;
	//bool operator==(const Matrix& masik) const;
	//bool operator!=(const Matrix& masik) const;
	//bool operator<(const Matrix& masik) const;
	//bool operator<=(const Matrix& masik) const;
	//bool operator>(const Matrix& masik) const;
	//bool operator>=(const Matrix& masik) const;

	Matrix& operator=(const Matrix& masik);
	Matrix& operator+=(const Matrix& masik);
	Matrix& operator-=(const Matrix& masik);
	Matrix& operator*=(const Matrix& masik);
	Matrix& operator/=(const Matrix& masik);
	Matrix& operator++();
	Matrix& operator--();
	Matrix operator++(int);
	Matrix operator--(int);
	double* operator[](int index);
	const double* operator[](int index) const;

	// barát függvények
	friend Matrix operator+(const Matrix& a, const Matrix& b);
	friend Matrix operator-(const Matrix& a, const Matrix& b);
	friend Matrix operator*(const Matrix& a, const Matrix& b);
	friend Matrix operator/(const Matrix& a, const Matrix& b);
	friend bool operator==(const Matrix& a, const Matrix& b);
	friend bool operator!=(const Matrix& a, const Matrix& b);
	friend bool operator<(const Matrix& a, const Matrix& b);
	friend bool operator<=(const Matrix& a, const Matrix& b);
	friend bool operator>(const Matrix& a, const Matrix& b);
	friend bool operator>=(const Matrix& a, const Matrix& b);
	friend std::ostream& operator<<(std::ostream& os, const Matrix& m);
	friend std::istream& operator>>(std::istream& is, Matrix& m);

};

#endif