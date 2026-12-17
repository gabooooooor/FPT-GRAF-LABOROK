#ifndef NYOMTATOK_H
#define NYOMTATOK_H

#include <iostream>
#include <string>

class Eszkoz {
private:
	std::string marka;
	bool bekapcsolva;
public:
	Eszkoz(const std::string& marka = "") : marka(marka), bekapcsolva(false) {}
	virtual ~Eszkoz() {}

	std::string getMarka() const { return marka; }
	bool isBekapcsolva() const { return bekapcsolva; }

	void bekapcsol() {
		bekapcsolva = true;
		std::cout << marka << " bekapcsolva." << std::endl;
	}
	void kikapcsol() {
		bekapcsolva = false;
		std::cout << marka << " kikapcsolva." << std::endl;
	}
};

class Nyomtato : public virtual Eszkoz {
public:
	Nyomtato(const std::string& marka = "") : Eszkoz(marka) {}

	void nyomtat() const {
		if (!isBekapcsolva())
		{
			std::cout << "A keszulek ki van kapcsolva!" << std::endl;
			return;
		}
		std::cout << "Nyomtatas..." << std::endl;
	}
};

class Szkenner : public virtual Eszkoz {
public:
	Szkenner(const std::string& marka = "") : Eszkoz(marka) {}

	void szkennel() const {
		if (!isBekapcsolva())
		{
			std::cout << "A keszulek ki van kapcsolva!" << std::endl;
			return;
		}
		std::cout << "Szkennelés..." << std::endl;
	}
};

class MultifunkcionalisNyomtato : public Nyomtato, public Szkenner {
public:
	MultifunkcionalisNyomtato(const std::string& marka = "") :
		Eszkoz(marka), Nyomtato(marka), Szkenner(marka) {
	}

	void masol() const {
		std::cout << "Masolas indul:" << std::endl;
		szkennel();
		nyomtat();
	}
};

#endif