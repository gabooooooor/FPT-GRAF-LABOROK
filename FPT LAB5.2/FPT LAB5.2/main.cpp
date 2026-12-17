#include <iostream>
#include "Pont2D.h"
#include "Pont3D.h"

using namespace std;

int main()
{
	// 2. feladat: Pont2D
	int n;
	cout << "Hany Pont2D legyen? ";
	cin >> n;
	Pont2D* t = new Pont2D[n];
	for (int i = 0; i < n; i++)
	{
		cout << i + 1 << ". pont (x y): ";
		cin >> t[i];
	}
	for (int i = 0; i < n; i++)
		cout << t[i] << endl;

	if (n >= 2)
	{
		cout << "t[0] - t[1] tavolsag: " << t[0].tavolsag(t[1]) << endl;
		cout << "t[0] + t[1] = " << t[0] + t[1] << endl;
		cout << "t[0] < t[1]: " << (t[0] < t[1]) << endl;
		cout << "t[0] == t[1]: " << (t[0] == t[1]) << endl;
		Pont2D k = t[0]++;
		cout << "post: " << k << ", utana: " << t[0] << endl;
		cout << "pre: " << ++t[0] << endl;
	}
	delete[] t;

	// Pont3D
	int m;
	cout << endl << "Hany Pont3D legyen? ";
	cin >> m;
	Pont3D* p = new Pont3D[m];
	for (int i = 0; i < m; i++)
	{
		cout << i + 1 << ". pont (x y z): ";
		cin >> p[i];
	}
	for (int i = 0; i < m; i++)
		cout << p[i] << endl;

	if (m >= 2)
	{
		cout << "p[0] - p[1] tavolsag: " << p[0].tavolsag(p[1]) << endl;
		cout << "p[0] + p[1] = " << p[0] + p[1] << endl;
		p[0] += p[1];
		cout << "p[0] += p[1] utan: " << p[0] << endl;
		cout << "p[0] > p[1]: " << (p[0] > p[1]) << endl;
	}
	delete[] p;
	return 0;
}