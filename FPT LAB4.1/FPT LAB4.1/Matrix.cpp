#include <iostream>
#include "Matrix.h"

using namespace std;

Matrix::Matrix(int sSz, int oSz) :
	sSz(sSz), oSz(oSz) {
	if (sSz <= 0 || oSz <= 0) {
		cout << "A sorok és oszlopok száma nem lehet negatív!" << endl;
		this->sSz = 1;
		this->oSz = 1;
	}
	this->elemek = new double* [this->sSz];
	for (int i = 0; i < this->sSz; i++) {
		this->elemek[i] = new double[this->oSz];
		for (int j = 0; j < this->oSz; j++) {
			this->elemek[i][j] = 0;
		}
	}
}

Matrix::Matrix(const Matrix& param) :
	sSz(param.sSz), oSz(param.oSz) {
	this->elemek = new double* [this->sSz];
	for (int i = 0; i < this->sSz; i++) {
		this->elemek[i] = new double[this->oSz];
		for (int j = 0; j < this->oSz; j++) {
			this->elemek[i][j] = param.elemek[i][j];
		}
	}
}

Matrix::~Matrix() {
	for (int i = 0; i < this->sSz; i++) {
		delete[] this->elemek[i];
	}
	delete[] this->elemek;
}

int Matrix::getSorSzam() const {
	return this->sSz;
}

int Matrix::getOszlopSzam() const {
	return this->oSz;
}

void Matrix::setElem(int sor, int oszlop, double ertek) {
	if (sor >= 0 && sor < sSz && oszlop >= 0 && oszlop < oSz) {
		this->elemek[sor][oszlop] = ertek;
	}
	else {
		cout << "Hibás index!" << endl;
	}
}

void Matrix::setSorSzam(int sSz) {
	if (sSz > 0) {
		double** ujElemek = new double* [sSz];
		for (int i = 0; i < sSz; i++) {
			ujElemek[i] = new double[oSz];
			for (int j = 0; j < oSz; j++) {
				if (i < this->sSz) {
					ujElemek[i][j] = this->elemek[i][j];
				}
				else {
					ujElemek[i][j] = 0;
				}
			}
		}
		for (int i = 0; i < this->sSz; i++) {
			delete[] this->elemek[i];
		}
		delete[] this->elemek;
		this->elemek = ujElemek;
		this->sSz = sSz;
	}
	else {
		cout << "A sorok száma nem lehet negatív!" << endl;
	}
}

void Matrix::setOszlopSzam(int oSz) {
	if (oSz > 0) {
		for (int i = 0; i < sSz; i++) {
			double* ujSor = new double[oSz];
			for (int j = 0; j < oSz; j++) {
				if (j < this->oSz) {
					ujSor[j] = this->elemek[i][j];
				}
				else {
					ujSor[j] = 0;
				}
			}
			delete[] this->elemek[i];
			this->elemek[i] = ujSor;
		}
		this->oSz = oSz;
	}
	else {
		cout << "Az oszlopok száma nem lehet negatív!" << endl;
	}
}

void Matrix::print() const {
	for (int i = 0; i < sSz; i++) {
		for (int j = 0; j < oSz; j++) {
			cout << this->elemek[i][j] << " ";
		}
		cout << endl;
	}
}

double* Matrix::operator[](int index) {
	if (index >= 0 && index < sSz) {
		return this->elemek[index];
	}
	else {
		cout << "Hibás index!" << endl;
		return nullptr;
	}
}

const double* Matrix::operator[](int index) const {
	if (index >= 0 && index < sSz) {
		return this->elemek[index];
	}
	else {
		cout << "Hibás index!" << endl;
		return nullptr;
	}
}

Matrix& Matrix::operator=(const Matrix& b) {
	if (this != &b) {
		for (int i = 0; i < this->sSz; i++)
			delete[] this->elemek[i];
		delete[] this->elemek;
		this->sSz = b.sSz;
		this->oSz = b.oSz;
		this->elemek = new double*[sSz];
		for (int i = 0;i < this->sSz;i++)
		{
			this->elemek[i] = new double[oSz];
			for (int j = 0;j < this->oSz;j++)
				this->elemek[i][j] = b.elemek[i][j];
		}
	}
	return *this;
}

Matrix& Matrix::operator+=(const Matrix& b) {
	if (this->sSz != b.sSz || this->oSz != b.oSz) {
		cout << "A mátrixok mérete nem egyezik!" << endl;
		return *this;
	}
	for (int i = 0; i < this->sSz; i++) {
		for (int j = 0; j < this->oSz; j++) {
			this->elemek[i][j] += b.elemek[i][j];
		}
	}
	return *this;
}

Matrix& Matrix::operator-=(const Matrix& b) {
	if (this->sSz != b.sSz || this->oSz != b.oSz) {
		cout << "A mátrixok mérete nem egyezik!" << endl;
		return *this;
	}
	for (int i = 0; i < this->sSz; i++) {
		for (int j = 0; j < this->oSz; j++) {
			this->elemek[i][j] -= b.elemek[i][j];
		}
	}
	return *this;
}

Matrix& Matrix::operator*=(const Matrix& b) {
	if (this->oSz != b.sSz) {
		cout << "A mátrixok szorzása nem lehetséges!" << endl;
		return *this;
	}
	Matrix eredmeny(this->sSz, b.oSz);
	for (int i = 0; i < eredmeny.sSz; i++) {
		for (int j = 0; j < eredmeny.oSz; j++) {
			for (int k = 0; k < this->oSz; k++) {
				eredmeny.elemek[i][j] += this->elemek[i][k] * b.elemek[k][j];
			}
		}
	}
	*this = eredmeny;
	return *this;
}

Matrix& Matrix::operator/=(const Matrix& b) {
	if (this->sSz != b.sSz || this->oSz != b.oSz) {
		cout << "A mátrixok mérete nem egyezik!" << endl;
		return *this;
	}
	for (int i = 0; i < this->sSz; i++) {
		for (int j = 0; j < this->oSz; j++) {
			if (b.elemek[i][j] == 0) {
				cout << "0-val nem lehet osztani!" << endl;
				return *this;
			}
			this->elemek[i][j] /= b.elemek[i][j];
		}
	}
	return *this;
}

Matrix& Matrix::operator++() {
	if (this->sSz != this->oSz) {
		cout << "Csak négyzetes mátrixoknál lehet ++ operátort használni!" << endl;
		return *this;
	}
	for (int i = 0; i < this->sSz; i++) {
		this->elemek[i][i]++;
	}
	return *this;
}

Matrix& Matrix::operator--() {
	if (this->sSz != this->oSz) {
		cout << "Csak négyzetes mátrixoknál lehet -- operátort használni!" << endl;
		return *this;
	}
	for (int i = 0; i < this->sSz; i++) {
		this->elemek[i][i]--;
	}
	return *this;
}

Matrix Matrix::operator++(int) {
	Matrix temp(*this);
	++(*this);
	return temp;
}

Matrix Matrix::operator--(int) {
	Matrix temp(*this);
	--(*this);
	return temp;
}

Matrix operator+(const Matrix& a, const Matrix& b) {
	Matrix eredmeny(a);
	eredmeny += b;
	return eredmeny;
}

Matrix operator-(const Matrix& a, const Matrix& b) {
	Matrix eredmeny(a);
	eredmeny -= b;
	return eredmeny;
}

Matrix operator*(const Matrix& a, const Matrix& b) {
	Matrix eredmeny(a);
	eredmeny *= b;
	return eredmeny;
}

Matrix operator/(const Matrix& a, const Matrix& b) {
	Matrix eredmeny(a);
	eredmeny /= b;
	return eredmeny;
}

bool operator==(const Matrix& a, const Matrix& b) {
	if (a.sSz != b.sSz || a.oSz != b.oSz) {
		return false;
	}
	for (int i = 0; i < a.sSz; i++) {
		for (int j = 0; j < a.oSz; j++) {
			if (a.elemek[i][j] != b.elemek[i][j]) {
				return false;
			}
		}
	}
	return true;
}

bool operator!=(const Matrix& a, const Matrix& b) {
	return !(a == b);
}

bool operator<(const Matrix& a, const Matrix& b) {
	if (a.sSz != b.sSz || a.oSz != b.oSz) {
		cout << "A mátrixok mérete nem egyezik!" << endl;
		return false;
	}
	for (int i = 0; i < a.sSz; i++) {
		for (int j = 0; j < a.oSz; j++) {
			if (a.elemek[i][j] >= b.elemek[i][j]) {
				return false;
			}
		}
	}
	return true;
}

bool operator<=(const Matrix& a, const Matrix& b) {
	if (a.sSz != b.sSz || a.oSz != b.oSz) {
		cout << "A mátrixok mérete nem egyezik!" << endl;
		return false;
	}
	for (int i = 0; i < a.sSz; i++) {
		for (int j = 0; j < a.oSz; j++) {
			if (a.elemek[i][j] > b.elemek[i][j]) {
				return false;
			}
		}
	}
	return true;
}

bool operator>(const Matrix& a, const Matrix& b) {
	if (a.sSz != b.sSz || a.oSz != b.oSz) {
		cout << "A mátrixok mérete nem egyezik!" << endl;
		return false;
	}
	for (int i = 0; i < a.sSz; i++) {
		for (int j = 0; j < a.oSz; j++) {
			if (a.elemek[i][j] <= b.elemek[i][j]) {
				return false;
			}
		}
	}
	return true;
}

bool operator>=(const Matrix& a, const Matrix& b) {
	if (a.sSz != b.sSz || a.oSz != b.oSz) {
		cout << "A mátrixok mérete nem egyezik!" << endl;
		return false;
	}
	for (int i = 0; i < a.sSz; i++) {
		for (int j = 0; j < a.oSz; j++) {
			if (a.elemek[i][j] < b.elemek[i][j]) {
				return false;
			}
		}
	}
	return true;
}

ostream& operator<<(ostream& os, const Matrix& m) {
	for (int i = 0; i < m.sSz; i++) {
		for (int j = 0; j < m.oSz; j++) {
			os << m.elemek[i][j] << " ";
		}
		os << endl;
	}
	return os;
}

istream& operator>>(istream& is, Matrix& m) {
	for (int i = 0; i < m.sSz; i++) {
		for (int j = 0; j < m.oSz; j++) {
			is >> m.elemek[i][j];
		}
	}
	return is;
}