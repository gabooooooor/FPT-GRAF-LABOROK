#include <iostream>

#define maxim 21

using namespace std;


int t;
int c;
int v[maxim];
int matrice[maxim][maxim] = { 0 };
int maxszin = 0;
int minszin = 0;
int ar[maxim];

const int maxsol = 100;
int ldAll[maxsol][maxim];
int ldDb = 0;
int loAll[maxsol][maxim];
int loDb = 0;

int osszead() {
	int ossz = 0;
	for (int i = 1; i <= t;i++) {
        ossz += ar[v[i]];
	}
	return ossz;
}

//void afis() {
//
//    int ossz = 0;
//    for (int i = 1; i <= t;i++) {
//        
//    }
//	if (ossz > maxszin) {
//		maxszin = ossz;
//	}
//	if (ossz < minszin || minszin == 0) {
//		minszin = ossz;
//	}
//
//    cout << "Legdragabb ut: " << maxszin << endl;
//    cout << "Legolcsobb ut: " << minszin << endl;
//}

void buildGraph() {
    for (int i = 1; i <= t; i++) {
        for (int j = i + 1; j <= t; j++) {
            if (j - i == 1 || j - i == 2) {
                matrice[i][j] = 1;
                matrice[j][i] = 1;
            }
        }
    }
}

bool ok(int k) {
    for (int i = 1; i <= k; i++) {
        if (matrice[i][k] && v[i] == v[k]) {
            return false;
        }
    }
    return true;
}

void feldolgoz() {
    int ossz = osszead();

    if (ossz > maxszin) {
        maxszin = ossz;
        ldDb = 0;
    }
    if (ossz == maxszin) {
        if (ldDb < maxsol) {
            for (int j = 1; j <= t; j++)
                ldAll[ldDb][j] = v[j];
        }
        ldDb++;
    }

    if (ossz < minszin || minszin == 0) {
        minszin = ossz;
        loDb = 0;
    }
    if (ossz == minszin) {
        if (loDb < maxsol) {
            for (int j = 1; j <= t; j++)
                loAll[loDb][j] = v[j];
        }
        loDb++;
    }
}

void back(int k) {
    for (int i = 1; i <= c; i++) {
        v[k] = i;
        if (ok(k)) {
            if (k == t) {
                feldolgoz();
            }
            else {
                back(k + 1);
            }
        }
    }
}

void iter() {
    int k = 1;
    v[k] = 0;                   // 0 = no color tried yet
    while (k > 0) {
        v[k]++;
        if (v[k] > c) {
            k--;                // no more colors here, step back
        }
        else if (ok(k)) {
            if (k == t) {
                feldolgoz();
            }
            else {
                k++;            // step forward
                v[k] = 0;
            }
        }
    }
}

void nullaz() {
    maxszin = 0;
    minszin = 0;
    ldDb = 0;
    loDb = 0;
}

void kiir() {
    int ldKiir = ldDb;
    if (ldKiir > maxsol)
        ldKiir = maxsol;
    int loKiir = loDb;
    if (loKiir > maxsol)
        loKiir = maxsol;

    cout << "Legdragabb szinezes: " << maxszin << " (" << ldDb << " db)" << endl;
    for (int s = 0; s < ldKiir; s++) {
        for (int i = 1; i <= t; i++)
            cout << ldAll[s][i] << " ";
        cout << endl;
    }

    cout << "Legolcsobb szinezes: " << minszin << " (" << loDb << " db)" << endl;
    for (int s = 0; s < loKiir; s++) {
        for (int i = 1; i <= t; i++)
            cout << loAll[s][i] << " ";
        cout << endl;
    }
}


int main()
{
    cout << "Csomopontok szama: ";
    cin >> t;
	cout << "Szinek szama: ";
	cin >> c;
    if (t >= maxim || c >= maxim) {
        cout << "Tul nagy ertek (max 20)" << endl;
        return 0;
    }

    for (int i = 1; i <= c;i++)
        ar[i] = i * 10;

    buildGraph();
    cout << "--- Rekurziv ---" << endl;
    back(1);
    kiir();

    nullaz();

    cout << "--- Iterativ ---" << endl;
    iter();
    kiir();

    return 0;
}