#ifndef ALLATOK_H
#define ALLATOK_H

#include <iostream>
#include <string>

class Allat {
private:
	std::string faj;
	int eletkor;
public:
	Allat(const std::string& faj = "", int eletkor = 0) : faj(faj), eletkor(eletkor) {}
	virtual ~Allat() {}

	std::string getFaj() const { return faj; }
	int getEletkor() const { return eletkor; }
	void setFaj(const std::string& faj) { this->faj = faj; }
	void setEletkor(int eletkor) { this->eletkor = eletkor; }

	virtual void heterotrof() const = 0;
};

class Emlos : public virtual Allat {
private:
	double hossz;
public:
	Emlos(const std::string& faj = "", int eletkor = 0, double hossz = 0) :
		Allat(faj, eletkor), hossz(hossz) {
	}

	double getHossz() const { return hossz; }
	void setHossz(double hossz) { this->hossz = hossz; }

	void szul() const { std::cout << "Elo utodot szul." << std::endl; }
	void heterotrof() const override {
		std::cout << "Az emlos heterotrof: mas szervezetekkel taplalkozik." << std::endl;
	}
};

class Madar : public virtual Allat {
private:
	int tollakSzama;
public:
	Madar(const std::string& faj = "", int eletkor = 0, int tollakSzama = 0) :
		Allat(faj, eletkor), tollakSzama(tollakSzama) {
	}

	int getTollakSzama() const { return tollakSzama; }
	void setTollakSzama(int tollakSzama) { this->tollakSzama = tollakSzama; }

	void repul() const { std::cout << "A madar repul." << std::endl; }
	void heterotrof() const override {
		std::cout << "A madar heterotrof: mas szervezetekkel taplalkozik." << std::endl;
	}
};

class Kacsacsouemlos : public Emlos, public Madar {
public:
	Kacsacsouemlos(const std::string& faj = "", int eletkor = 0, double hossz = 0, int tollakSzama = 0) :
		Allat(faj, eletkor), Emlos(faj, eletkor, hossz), Madar(faj, eletkor, tollakSzama) {
	}

	void ketelt() const { std::cout << "Ketelt: az emlosok es a madarak tulajdonsagait is hordozza." << std::endl; }
	void heterotrof() const override {
		std::cout << "A kacsacsoru emlos heterotrof: vizi elolenyekkel taplalkozik." << std::endl;
	}
};

#endif