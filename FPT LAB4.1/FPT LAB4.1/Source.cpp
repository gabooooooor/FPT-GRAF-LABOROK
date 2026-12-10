#include <iostream>
#include <windows.h>
//#include "Tortek.h"
#include "Komplex.h"
#include "Matrix.h"


using namespace std;
int main() {
	SetConsoleOutputCP(CP_UTF8);
	/*
	1 FELADAT
	Tortek c(3, 4);
	(c + Tortek(1, 2)).print();   // 5/4
	(c + 2).print();              // 11/4
	(2 + c).print();              // ?
	(c - Tortek(1, 2)).print();   // 2/8
	(2 - c).print();              // 5/4
	(c * 2).print();              // 6/4
	(c / Tortek(1, 2)).print();   // 6/4
	(2 / c).print();              // 8/3
	cout << (Tortek(1, 2) < Tortek(3, 4)) << endl;    // 1
	cout << (Tortek(3, 4) < Tortek(3, 4)) << endl;    // 0
	cout << (Tortek(1, 2) == Tortek(2, 4)) << endl;   // 1
	cout << (Tortek(1, 2) != Tortek(2, 4)) << endl;   // 0
	cout << (Tortek(3, -4) < Tortek(1, 2)) << endl;   // 1
	Tortek a(3, 4), b(1, 2), c, d, e;

	// =
	c = a;
	cout << c << endl;            // 3/4
	d = e = a;                    // láncolt értékadás
	cout << d << " " << e << endl; // 3/4 3/4
	a = a;                        // önhozzárendelés
	cout << a << endl;            // 3/4

	// += -= *= /=
	c = a; c += b; cout << c << endl;   // 10/8
	c = a; c -= b; cout << c << endl;   // 2/8
	c = a; c *= b; cout << c << endl;   // 3/8
	c = a; c /= b; cout << c << endl;   // 6/4

	// ++ és --
	Tortek p(1, 2);
	cout << p++ << endl;          // 1/2   (a régi érték)
	cout << p << endl;            // 3/2
	cout << ++p << endl;          // 5/2
	cout << p-- << endl;          // 5/2
	cout << p << endl;            // 3/2
	cout << --p << endl;          // 1/2

	// >> és <<
	Tortek x;
	cout << "Írj be egy törtet (pl. 5/8): ";
	cin >> x;
	cout << "Beolvasva: " << x << endl;

	// típuskonverzió (explicit esetén static_cast kell)
	cout << static_cast<double>(Tortek(3, 4)) << endl;   // 0.75

	// a régi tesztek újra
	cout << (a + 2) << endl;      // ha itt ambiguous hibát kapsz, lásd a 5. pontot
	cout << (2 + a) << endl;      // 11/4
	return 0;
	*/
	/*
	// 2 FELADAT
	Komplex a(3, 4), b(1, -2), c;

	cout << a + b << endl;    // 4 + 2i
	cout << a - b << endl;    // 2 + 6i
	cout << a * b << endl;    // 11 - 2i
	cout << a / b << endl;    // -1 + 2i
	cout << (a + 2) << endl;  // 5 + 4i
	cout << (2 + a) << endl;  // 5 + 4i

	c = a; c += b; cout << c << endl;   // 4 + 2i
	c = a; c -= b; cout << c << endl;   // 2 + 6i
	c = a; c *= b; cout << c << endl;   // 11 - 2i
	c = a; c /= b; cout << c << endl;   // -1 + 2i
	c /= Komplex(0, 0);                 // hibaüzenet, c nem változik

	Komplex p(1, 1);
	cout << p++ << endl;   // 1 + 1i
	cout << p << endl;     // 2 + 1i
	cout << ++p << endl;   // 3 + 1i
	cout << p-- << endl;   // 3 + 1i
	cout << --p << endl;   // 1 + 1i

	cout << (a == Komplex(3, 4)) << endl;   // 1
	cout << (a != b) << endl;               // 1
	cout << (b < a) << endl;                // 1 (modulus: 2.23 < 5)
	cout << (a >= a) << endl;               // 1

	cout << ::modulus(a) << endl;           // 5
	cout << konjugalt(a) << endl;           // 3 - 4i
	cout << static_cast<double>(a) << endl; // 5

	cout << "Írj be egy komplex számot (pl. 2 - 3i): ";
	cin >> c;
	cout << "Beolvasva: " << c << endl;

	return 0;
	*/

	Matrix a(2, 2), b(2, 2), c;
	a[0][0] = 1; a[0][1] = 2;
	a[1][0] = 3; a[1][1] = 4;

	b[0][0] = 5; b[0][1] = 6;
	b[1][0] = 7; b[1][1] = 8;

	cout << "a + b:\n" << a + b << endl;   // 6 8 / 10 12
	cout << "a - b:\n" << a - b << endl;   // -4 -4 / -4 -4
	cout << "a * b:\n" << a * b << endl;   // 19 22 / 43 50
	cout << "b / a:\n" << b / a << endl;   // 5 3 / 2.33333 2

	c = a; c += b; cout << "c += b:\n" << c << endl; // 6 8 / 10 12
	c = a; c -= b; cout << "c -= b:\n" << c << endl; // -4 -4 / -4 -4
	c = a; c *= b; cout << "c *= b:\n" << c << endl; // 19 22 / 43 50
	c = b; c /= a; cout << "c /= a:\n" << c << endl; // 5 3 / 2.33333 2

	Matrix r1(2, 3), r2(3, 2);
	r1[0][0] = 1; r1[0][1] = 2; r1[0][2] = 3;
	r1[1][0] = 4; r1[1][1] = 5; r1[1][2] = 6;
	r2[0][0] = 1; r2[0][1] = 2;
	r2[1][0] = 3; r2[1][1] = 4;
	r2[2][0] = 5; r2[2][1] = 6;
	c = r1 * r2;
	cout << "r1 * r2:\n" << c << endl;     // 22 28 / 49 64

	Matrix p(2, 2);
	p[0][0] = 1; p[0][1] = 2;
	p[1][0] = 3; p[1][1] = 4;
	cout << "p++:\n" << p++ << endl;       // 1 2 / 3 4
	cout << "p:\n" << p << endl;           // 2 2 / 3 5
	cout << "++p:\n" << ++p << endl;       // 3 2 / 3 6
	cout << "p--:\n" << p-- << endl;       // 3 2 / 3 6
	cout << "--p:\n" << --p << endl;       // 1 2 / 3 4

	cout << (a == a) << endl;              // 1
	cout << (a != b) << endl;              // 1
	cout << (a < b) << endl;               // 1
	cout << (b >= a) << endl;              // 1

	Matrix m(2, 2);
	cout << "Írj be 4 számot egy 2x2-es mátrixhoz: ";
	cin >> m;
	cout << "Beolvasva:\n" << m << endl;
}
