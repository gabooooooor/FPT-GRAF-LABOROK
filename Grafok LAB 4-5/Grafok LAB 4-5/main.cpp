#include <iostream>
#include <chrono>
#include <fstream>

using namespace std;

#define MAX 20
#define N 8                     // a flood fill kepenek merete

long long ciklus = 0;
int utakDb = 0;
int maxKoltseg = 0;
int minKoltseg = 0;

struct Path {
    int nodes[MAX];
    int len;
    int cost;
};
Path gLd, gLo;                  // legdragabb, legolcsobb ut (rajzolashoz)

int viz[MAX];                   // volt-e mar ott (0/1)
int allapot[MAX];               // 0 = nem lattuk, 1 = feldolgozas alatt, 2 = kesz
int ut[MAX];                    // az aktualis ut a DFS-ben
int verem[MAX];                 // topologiai rendezeshez
int vtop = 0;

int bal[MAX], jobb[MAX];        // fa
int kep[N][N];                  // flood fill kep
bool szim = false;              // kiirjuk-e a lepeseket

// ---------- gráf építés ----------
void addEdgeNo(int a, int b, int w, int graf[MAX][MAX]) {
    graf[a][b] = w;
    graf[b][a] = w;
}

void addEdgeDir(int a, int b, int w, int graf[MAX][MAX]) {
    graf[a][b] = w;
}

void testGraph(int n, int graf[MAX][MAX]) {
    for (int i = 1; i <= n; i++)
        for (int j = i + 1; j <= n; j++)
            if (j - i == 1 || j - i == 2)
                addEdgeNo(i, j, i + j, graf);
}

void testGraphDir(int n, int graf[MAX][MAX]) {
    for (int i = 1; i <= n; i++)
        for (int j = i + 1; j <= n; j++)
            if (j - i == 1 || j - i == 2)
                addEdgeDir(i, j, i + j, graf);
}

void nullaz() {
    for (int i = 0; i < MAX; i++) {
        viz[i] = 0;
        allapot[i] = 0;
    }
}

// ---------- a) fa bejárások ----------
void preorder(int x) {
    if (x == 0) return;
    cout << x << " ";
    preorder(bal[x]);
    preorder(jobb[x]);
}

void inorder(int x) {
    if (x == 0) return;
    inorder(bal[x]);
    cout << x << " ";
    inorder(jobb[x]);
}

void postorder(int x) {
    if (x == 0) return;
    postorder(bal[x]);
    postorder(jobb[x]);
    cout << x << " ";
}

// ---------- b) körök ----------
// irányított: ha olyan csúcsba lépünk, ami "feldolgozás alatt" van (1), az kör
bool korIr(int n, int graf[MAX][MAX], int v) {
    allapot[v] = 1;
    for (int j = 1; j <= n; j++) {
        ciklus++;
        if (graf[v][j]) {
            if (allapot[j] == 1) return true;
            if (allapot[j] == 0 && korIr(n, graf, j)) return true;
        }
    }
    allapot[v] = 2;
    return false;
}

bool vanKorIr(int n, int graf[MAX][MAX]) {
    nullaz();
    for (int i = 1; i <= n; i++)
        if (allapot[i] == 0 && korIr(n, graf, i))
            return true;
    return false;
}

// irányítatlan: ha olyan már látott szomszéd van, ami nem a szülő, az kör
bool korNo(int n, int graf[MAX][MAX], int v, int szulo) {
    viz[v] = 1;
    for (int j = 1; j <= n; j++) {
        ciklus++;
        if (graf[v][j]) {
            if (!viz[j]) {
                if (korNo(n, graf, j, v)) return true;
            }
            else if (j != szulo) {
                return true;
            }
        }
    }
    return false;
}

bool vanKorNo(int n, int graf[MAX][MAX]) {
    nullaz();
    for (int i = 1; i <= n; i++)
        if (!viz[i] && korNo(n, graf, i, 0))
            return true;
    return false;
}

// ---------- c) topologiai rendezés ----------
void topoDFS(int n, int graf[MAX][MAX], int v) {
    viz[v] = 1;
    for (int j = 1; j <= n; j++)
        if (graf[v][j] && !viz[j])
            topoDFS(n, graf, j);
    verem[vtop++] = v;          // csak azutan tesszuk be, hogy a szomszedai kesz vannak
}

void topoSort(int n, int graf[MAX][MAX]) {
    if (vanKorIr(n, graf)) {
        cout << "Van kor, nem DAG, nincs topologiai rendezes" << endl;
        return;
    }
    nullaz();
    vtop = 0;
    for (int i = 1; i <= n; i++)
        if (!viz[i])
            topoDFS(n, graf, i);
    cout << "Topologiai sorrend: ";
    for (int i = vtop - 1; i >= 0; i--)     // forditva olvassuk ki a veremet
        cout << verem[i] << " ";
    cout << endl;
}

// ---------- d) összes út DFS-sel ----------
void kiirPath(Path p) {
    cout << "Path: ";
    for (int i = 0; i < p.len; i++)
        cout << p.nodes[i] << " ";
    cout << "Cost= " << p.cost << endl;
}

void dfsUtak(int n, int graf[MAX][MAX], int v, int end, int hossz, int koltseg, bool kiir) {
    ut[hossz] = v;
    hossz++;
    viz[v] = 1;

    if (v == end) {
        utakDb++;
        if (kiir) {
            Path p;
            p.len = hossz;
            p.cost = koltseg;
            for (int i = 0; i < hossz; i++) p.nodes[i] = ut[i];
            kiirPath(p);
        }
        if (utakDb == 1 || koltseg > maxKoltseg) {
            maxKoltseg = koltseg;
            gLd.len = hossz;
            gLd.cost = koltseg;
            for (int i = 0; i < hossz; i++) gLd.nodes[i] = ut[i];
        }
        if (utakDb == 1 || koltseg < minKoltseg) {
            minKoltseg = koltseg;
            gLo.len = hossz;
            gLo.cost = koltseg;
            for (int i = 0; i < hossz; i++) gLo.nodes[i] = ut[i];
        }
    }
    else {
        for (int j = 1; j <= n; j++) {
            ciklus++;
            if (graf[v][j] && !viz[j])
                dfsUtak(n, graf, j, end, hossz, koltseg + graf[v][j], kiir);
        }
    }
    viz[v] = 0;                 // visszalepes (backtracking), hogy mas uton megint hasznalhato legyen
}

void osszesUt(int n, int graf[MAX][MAX], int start, int end, bool kiir) {
    ciklus = 0;
    utakDb = 0;
    maxKoltseg = 0;
    minKoltseg = 0;
    nullaz();
    dfsUtak(n, graf, start, end, 0, 0, kiir);
    if (kiir) {
        if (utakDb == 0) cout << "Nincs ut" << endl;
        else {
            cout << "Legdragabb ut: "; kiirPath(gLd);
            cout << "Legolcsobb ut: "; kiirPath(gLo);
        }
    }
}

// ---------- e) flood fill ----------
void kepBeallit() {
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            kep[i][j] = 0;
    for (int i = 0; i < N; i++) {           // keret (fal)
        kep[i][0] = 1;
        kep[i][N - 1] = 1;
        kep[0][i] = 1;
        kep[N - 1][i] = 1;
    }
    kep[3][2] = 1; kep[3][3] = 1; kep[3][4] = 1; kep[4][4] = 1;   // belso fal
}

void kiirKep() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (kep[i][j] == 1) cout << "# ";                 // fal
            else if (kep[i][j] == 2) cout << "\033[41m  \033[0m";  // piros hatter = kitoltott
            else cout << ". ";                                // ures
        }
        cout << endl;
    }
    cout << "-----------------" << endl;
}

void floodFill(int x, int y, int regi, int uj) {
    if (x < 0 || x >= N || y < 0 || y >= N) return;   // kilogott a kepbol
    if (kep[x][y] != regi) return;                    // nem a regi szin
    kep[x][y] = uj;
    ciklus++;
    if (szim) kiirKep();
    floodFill(x + 1, y, regi, uj);
    floodFill(x - 1, y, regi, uj);
    floodFill(x, y + 1, regi, uj);
    floodFill(x, y - 1, regi, uj);
}

// ---------- f) vizualizáció (Graphviz) ----------
bool elOnPath(const Path& p, int a, int b) {
    for (int i = 0; i + 1 < p.len; i++)
        if (p.nodes[i] == a && p.nodes[i + 1] == b) return true;
    return false;
}

void exportDot(int n, int graf[MAX][MAX], bool irany, const char* fajl) {
    ofstream f(fajl);
    f << (irany ? "digraph" : "graph") << " G {\n  rankdir=LR;\n  node [shape=circle];\n";
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= n; j++) {
            if (!graf[i][j]) continue;
            if (!irany && j < i) continue;
            bool dr = elOnPath(gLd, i, j) || (!irany && elOnPath(gLd, j, i));
            bool ol = elOnPath(gLo, i, j) || (!irany && elOnPath(gLo, j, i));
            f << "  " << i << (irany ? " -> " : " -- ") << j
                << " [label=\"" << graf[i][j] << "\"";
            if (ol)      f << ", color=green, penwidth=3";
            else if (dr) f << ", color=red, penwidth=3";
            f << "];\n";
        }
    f << "}\n";
}

int main()
{
    int ns[] = { 5, 7, 9, 11, 13 };
    int repeat[] = { 1000, 1000, 100, 10, 1 };

    for (int k = 0; k < 5; k++) {
        int n = ns[k];
        int graf[MAX][MAX] = { 0 };
        testGraph(n, graf);

        // one run to check the result
        osszesUt(n, graf, 1, n, false);
        cout << "n=" << n << "  utak=" << utakDb << "  max=" << maxKoltseg
            << "  min=" << minKoltseg << "  ciklus=" << ciklus << endl;

        // measuring: the same run repeated
        auto kezd = chrono::high_resolution_clock::now();
        for (int r = 0; r < repeat[k]; r++)
            osszesUt(n, graf, 1, n, false);
        auto veg = chrono::high_resolution_clock::now();

        double osszes = chrono::duration<double, milli>(veg - kezd).count();
        cout << "   ismetlesek: " << repeat[k]
            << "  egy futas: " << osszes / repeat[k] << " ms" << endl;
    }
    return 0;
}