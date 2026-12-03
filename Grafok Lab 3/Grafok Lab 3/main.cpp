/*
B
#include <iostream>
using namespace std;

#define MAX 20

void bfs_NO(int n, int graf[MAX][MAX], int start) {
    int viz[MAX] = { 0 };
    int coada[MAX];
    int p = 1, u = 1;
    coada[1] = start;
    viz[start] = 1;

    while (p <= u) {
        int v = coada[p++];
        cout << v << " ";
        for (int i = 1; i <= n; i++) {
            if (graf[v][i] && !viz[i]) {
                u++;
                coada[u] = i;
                viz[i] = 1;
            }
        }
    }
    cout << endl;
}

void addEdge(int a, int b, int graf[MAX][MAX]) {
    graf[a][b] = 1;
}


int main()
{

    int n = 7;
    int graf[MAX][MAX] = { 0 };

    addEdge(1, 2, graf);
	addEdge(1, 5, graf);
	addEdge(2, 3, graf);
	addEdge(3, 7, graf);
	addEdge(4, 7, graf);
	addEdge(5, 6, graf);
	addEdge(6, 7, graf);

    int start;
    cout << "Nod start: ";
    cin >> start;
    bfs_NO(n, graf, start);
}*/
/*
C
#include <iostream>
using namespace std;

#define MAX 20
#define MAXP 1000

struct Path {
    int nodes[MAX];
    int len;
};

bool inPath(Path p, int x)
{
    for (int i = 0; i < p.len;i++)
        if (p.nodes[i] == x)
            return true;
    return false;
}

void allPaths(int n, int graf[MAX][MAX], int start, int end)
{
    static Path coada[MAXP];
    int p = 0, u = 0;
    int found = 0;
    coada[0].nodes[0] = start;
    coada[0].len = 1;

    while (p <= u)
    {
        Path cur = coada[p];
        p++;
        int last = cur.nodes[cur.len - 1];

        if (last == end)
        {
            cout << "Path " << found << ": ";
            for (int i = 0; i < cur.len; i++)
                cout << cur.nodes[i] << " ";
            cout << endl;
            found++;
        }
        else
        {
            for (int j = 1; j <= n; j++)
            {
                if (graf[last][j] && !inPath(cur, j))
                {
                    Path newPath = cur;
                    newPath.nodes[newPath.len] = j;
                    newPath.len++;
                    u++;
                    coada[u] = newPath;
                }
            }
        }
    }
    if (found == 0)
        cout << "Nincs ut" << endl;
}

void bfs_O(int n, int graf[MAX][MAX], int start) {
    int viz[MAX] = { 0 };
    int coada[MAX];
    int p = 1, u = 1;
    coada[1] = start;
    viz[start] = 1;

    while (p <= u) {
        int v = coada[p++];
        cout << v << " ";
        for (int i = 1; i <= n; i++) {
            if (graf[v][i] && !viz[i]) {
                u++;
                coada[u] = i;
                viz[i] = 1;
            }
        }
    }
    cout << endl;
}

void addEdge(int a, int b, int graf[MAX][MAX]) {
    graf[a][b] = 1;
}


int main()
{
    int n = 7;
    int graf[MAX][MAX] = { 0 };

    addEdge(1, 2, graf);
    addEdge(1, 3, graf);   // new
    addEdge(1, 5, graf);
    addEdge(2, 3, graf);
    addEdge(3, 7, graf);
    addEdge(4, 7, graf);
    addEdge(5, 6, graf);
    addEdge(5, 7, graf);   // new
    addEdge(6, 7, graf);

    int start, end;
    cout << "Nod start: ";
    cin >> start;
    cout << "Nod end: ";
    cin >> end;
    allPaths(n, graf, start, end);
}*/
/*
D
#include <iostream>
#include <chrono>

using namespace std;

long long ciklus = 0;      
int utakDb = 0;            
int maxKoltseg = 0;        
int minKoltseg = 0;

#define MAX 20
#define MAXP 50000

struct Path {
    int nodes[MAX];
    int len;
    int cost;
};

bool inPath(Path p, int x)
{
    for (int i = 0; i < p.len;i++)
        if (p.nodes[i] == x)
            return true;
    return false;
}

void allPaths(int n, int graf[MAX][MAX], int start, int end)
{
    static Path coada[MAXP];
    int p = 0, u = 0;
    int found = 0;
    coada[0].nodes[0] = start;
    coada[0].len = 1;

    while (p <= u)
    {
        Path cur = coada[p];
        p++;
        int last = cur.nodes[cur.len - 1];

        if (last == end)
        {
            cout << "Path " << found << ": ";
            for (int i = 0; i < cur.len; i++)
                cout << cur.nodes[i] << " ";
            cout << endl;
            found++;
        }
        else
        {
            for (int j = 1; j <= n; j++)
            {
                if (graf[last][j] && !inPath(cur, j))
                {
                    Path newPath = cur;
                    newPath.nodes[newPath.len] = j;
                    newPath.len++;
                    u++;
                    coada[u] = newPath;
                }
            }
        }
    }
    if (found == 0)
        cout << "Nincs ut" << endl;
}

void bfs_O(int n, int graf[MAX][MAX], int start) {
    int viz[MAX] = { 0 };
    int coada[MAX];
    int p = 1, u = 1;
    coada[1] = start;
    viz[start] = 1;

    while (p <= u) {
        int v = coada[p++];
        cout << v << " ";
        for (int i = 1; i <= n; i++) {
            if (graf[v][i] && !viz[i]) {
                u++;
                coada[u] = i;
                viz[i] = 1;
            }
        }
    }
    cout << endl;
}

void addEdge(int a, int b, int graf[MAX][MAX]) {
    graf[a][b] = 1;
}

void addEdgeNo(int a, int b,int w, int graf[MAX][MAX]) {
    graf[a][b] = w;
    graf[b][a] = w;
}

void kiirPath(Path p)
{
    cout << "Path: ";
    for (int i = 0; i < p.len; i++)
        cout << p.nodes[i] << " ";
    cout << "Cost= " << p.cost << endl;
}

void bestPaths(int n, int graf[MAX][MAX], int start, int end, bool kiir)
{
    ciklus = 0;
    maxKoltseg = 0;
    minKoltseg = 0;
    static Path coada[MAXP];
    int p = 0, u = 0;
    int found = 0;
    Path ld, lo;

    coada[0].nodes[0] = start;
    coada[0].len = 1;
    coada[0].cost = 0;

    while (p <= u)
    {
        Path cur = coada[p];
        p++;
        int last = cur.nodes[cur.len - 1];

        if (last == end) {
            if (kiir)
                kiirPath(cur);
            if (found == 0 || cur.cost > ld.cost) {
                ld = cur;
            }
            if (found == 0 || cur.cost < lo.cost) {    // < and not <=, see the note below
                lo = cur;
            }
            found++;
        }
        else {
            for (int j = 1; j <= n; j++) {
                ciklus++;
                if (graf[last][j] && !inPath(cur, j)) {
                    Path newPath = cur;
                    newPath.nodes[newPath.len] = j;
                    newPath.len++;
                    newPath.cost += graf[last][j];
                    u++;
                    coada[u] = newPath;
                }
            }
        }
    }

    utakDb = found;
    if (found > 0) {
        maxKoltseg = ld.cost;
        minKoltseg = lo.cost;
        if (kiir) {
            cout << "Legdragabb ut: ";
            kiirPath(ld);
            cout << "Legolcsobb ut: ";
            kiirPath(lo);
        }
    }
    else if (kiir) {
        cout << "Nincs ut" << endl;
    }
}

void testGraph(int n, int graf[MAX][MAX]) {
    for (int i = 1; i <= n; i++)
        for (int j = i + 1; j <= n; j++)
            if (j - i == 1 || j - i == 2)
                addEdgeNo(i, j, i + j, graf);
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
        bestPaths(n, graf, 1, n, false);
        cout << "n=" << n << "  utak=" << utakDb << "  max=" << maxKoltseg
            << "  min=" << minKoltseg << "  ciklus=" << ciklus << endl;

        // measuring: the same run repeated
        auto kezd = chrono::high_resolution_clock::now();
        for (int r = 0; r < repeat[k]; r++)
            bestPaths(n, graf, 1, n, false);
        auto veg = chrono::high_resolution_clock::now();

        double osszes = chrono::duration<double, milli>(veg - kezd).count();
        cout << "   ismetlesek: " << repeat[k]
            << "  egy futas: " << osszes / repeat[k] << " ms" << endl;
    }
    return 0;
}*/

#include <iostream>
#include <chrono>
#include <fstream>

using namespace std;

long long ciklus = 0;
int utakDb = 0;
int maxKoltseg = 0;
int minKoltseg = 0;

#define MAX 20
#define MAXP 50000

struct Path {
    int nodes[MAX];
    int len;
    int cost;
};

Path gLd, gLo;

bool inPath(Path p, int x)
{
    for (int i = 0; i < p.len;i++)
        if (p.nodes[i] == x)
            return true;
    return false;
}

void allPaths(int n, int graf[MAX][MAX], int start, int end)
{
    static Path coada[MAXP];
    int p = 0, u = 0;
    int found = 0;
    coada[0].nodes[0] = start;
    coada[0].len = 1;

    while (p <= u)
    {
        Path cur = coada[p];
        p++;
        int last = cur.nodes[cur.len - 1];

        if (last == end)
        {
            cout << "Path " << found << ": ";
            for (int i = 0; i < cur.len; i++)
                cout << cur.nodes[i] << " ";
            cout << endl;
            found++;
        }
        else
        {
            for (int j = 1; j <= n; j++)
            {
                if (graf[last][j] && !inPath(cur, j))
                {
                    Path newPath = cur;
                    newPath.nodes[newPath.len] = j;
                    newPath.len++;
                    u++;
                    coada[u] = newPath;
                }
            }
        }
    }
    if (found == 0)
        cout << "Nincs ut" << endl;
}

void bfs_O(int n, int graf[MAX][MAX], int start) {
    int viz[MAX] = { 0 };
    int coada[MAX];
    int p = 1, u = 1;
    coada[1] = start;
    viz[start] = 1;

    while (p <= u) {
        int v = coada[p++];
        cout << v << " ";
        for (int i = 1; i <= n; i++) {
            if (graf[v][i] && !viz[i]) {
                u++;
                coada[u] = i;
                viz[i] = 1;
            }
        }
    }
    cout << endl;
}

void addEdge(int a, int b, int graf[MAX][MAX]) {
    graf[a][b] = 1;
}

void addEdgeNo(int a, int b, int w, int graf[MAX][MAX]) {
    graf[a][b] = w;
    graf[b][a] = w;
}

void kiirPath(Path p)
{
    cout << "Path: ";
    for (int i = 0; i < p.len; i++)
        cout << p.nodes[i] << " ";
    cout << "Cost= " << p.cost << endl;
}

void bestPaths(int n, int graf[MAX][MAX], int start, int end, bool kiir)
{
    ciklus = 0;
    maxKoltseg = 0;
    minKoltseg = 0;
    static Path coada[MAXP];
    int p = 0, u = 0;
    int found = 0;
    Path ld, lo;

    coada[0].nodes[0] = start;
    coada[0].len = 1;
    coada[0].cost = 0;

    while (p <= u)
    {
        Path cur = coada[p];
        p++;
        int last = cur.nodes[cur.len - 1];

        if (last == end) {
            if (kiir)
                kiirPath(cur);
            if (found == 0 || cur.cost > ld.cost) {
                ld = cur;
            }
            if (found == 0 || cur.cost < lo.cost) {    // < and not <=, see the note below
                lo = cur;
            }
            found++;
        }
        else {
            for (int j = 1; j <= n; j++) {
                ciklus++;
                if (graf[last][j] && !inPath(cur, j)) {
                    Path newPath = cur;
                    newPath.nodes[newPath.len] = j;
                    newPath.len++;
                    newPath.cost += graf[last][j];
                    u++;
                    coada[u] = newPath;
                }
            }
        }
    }

    utakDb = found;
    if (found > 0) {
        maxKoltseg = ld.cost;
        minKoltseg = lo.cost;
        gLd = ld;
        gLo = lo;
        if (kiir) {
            cout << "Legdragabb ut: ";
            kiirPath(ld);
            cout << "Legolcsobb ut: ";
            kiirPath(lo);
        }
    }
    else if (kiir) {
        cout << "Nincs ut" << endl;
    }
}

void testGraph(int n, int graf[MAX][MAX]) {
    for (int i = 1; i <= n; i++)
        for (int j = i + 1; j <= n; j++)
            if (j - i == 1 || j - i == 2)
                addEdgeNo(i, j, i + j, graf);
}

void addEdgeDir(int a, int b, int w, int graf[MAX][MAX]) {
    graf[a][b] = w;
}

void testGraphDir(int n, int graf[MAX][MAX]) {
    for(int i = 1; i<=n;i++)
        for(int j = i+1; j<=n;j++)
			if (j - i == 1 || j - i == 2)
				addEdgeDir(i, j, i + j, graf);
}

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
            if (!irany && j < i) continue;           // irányítatlannál egyszer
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
        bestPaths(n, graf, 1, n, false);
        cout << "n=" << n << "  utak=" << utakDb << "  max=" << maxKoltseg
            << "  min=" << minKoltseg << "  ciklus=" << ciklus << endl;

        // measuring: the same run repeated
        auto kezd = chrono::high_resolution_clock::now();
        for (int r = 0; r < repeat[k]; r++)
            bestPaths(n, graf, 1, n, false);
        auto veg = chrono::high_resolution_clock::now();

        double osszes = chrono::duration<double, milli>(veg - kezd).count();
        cout << "   ismetlesek: " << repeat[k]
            << "  egy futas: " << osszes / repeat[k] << " ms" << endl;
    }

    int n = 7;
    int g1[MAX][MAX] = { 0 }, g2[MAX][MAX] = { 0 };

    testGraph(n, g1);
    bestPaths(n, g1, 1, n, true);
    exportDot(n, g1, false, "irányítatlan.dot");

    testGraphDir(n, g2);
    bestPaths(n, g2, 1, n, true);
    exportDot(n, g2, true, "iranyitott.dot");

    return 0;
}