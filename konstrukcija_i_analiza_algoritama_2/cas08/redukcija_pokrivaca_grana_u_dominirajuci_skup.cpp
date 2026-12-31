#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
#include <cstdlib>
using namespace std;

// Osnova programa je pripremljena za radionicu prema skripti 09.
// Učitavanje, provere granica ulaza i ispis već su napisani.
int neispravan_ulaz() {
    cout << "NEISPRAVAN_ULAZ\n";
    return 0;
}
bool kraj_ulaza() {
    string visak;
    return !(cin >> visak);
}

// Prost neusmeren graf; ponovljena grana se pamti samo jednom.
bool ucitaj_graf(vector<vector<int>>& g, int najveci_n = 60) {
    int n, m;
    if(!(cin >> n >> m) || n < 0 || n > najveci_n || m < 0 || m > 3600)
        return false;
    g.assign(n, vector<int>(n, 0));
    for(int e = 0; e < m; e++) {
        int u, v;
        if(!(cin >> u >> v) || u < 0 || v < 0 || u >= n || v >= n || u == v)
            return false;
        g[u][v] = g[v][u] = 1;
    }
    return true;
}
bool ucitaj_skup(vector<int>& skup) {
    int r;
    if(!(cin >> r) || r < 0 || r > 120)
        return false;
    skup.resize(r);
    for(int i = 0; i < r; i++)
        if(!(cin >> skup[i]))
            return false;
    return true;
}

void ispisi_graf(const vector<vector<int>>& g, int k) {
    int n = (int)g.size();
    for(int i = 0; i < n; i++) {
        if((int)g[i].size() != n) {
            cout << "NEISPRAVAN_REZULTAT\n";
            return;
        }
    }
    int m = 0;
    for(int i = 0; i < n; i++)
        for(int j = i + 1; j < n; j++)
            if(g[i][j])
                m++;
    cout << n << ' ' << m << ' ' << k << '\n';
    for(int i = 0; i < n; i++)
        for(int j = i + 1; j < n; j++) {
            if(g[i][j])
                cout << i << ' ' << j << '\n';
        }
}

vector<vector<int>> pokrivac_u_dominirajuci(const vector<vector<int>>& g) {
    int n = (int)g.size();

    // TODO 1. Prebroj grane i odredi čvorove koji imaju bar jednog suseda.
    // TODO 2. Neizolovanima dodeli nove brojeve0,...,r-1, po starom redosledu.
    vector<int> nova_oznaka(n, -1);
    int         r = 0;
    int         m = 0; // m je broj grana
    for(int u = 0; u < n; u++) {
        bool izolovan = true;
        for(int v = 0; v < n; v++) {
            if(g[u][v] == 1) {
                izolovan = false;
            }
        }

        if(!izolovan) {
            nova_oznaka[u] = r++;
        }

        for(int v = u + 1; v < n; v++) {
            if(g[u][v] == 1) {
                m++;
            }
        }
    }

    // TODO 3. Novi graf ima r+m čvorova. Za svaku staru granu (u,v), u<v,
    //         dodaj staru granu između novih oznaka i novi čvor r+t.
    //         Taj novi čvor spoji sa oba kraja. Sve grane su neusmerene.
    // Izolovan čvor ne utiče na pokrivač grana, ali bi zahtevao mesto u
    // dominirajućem skupu kada bismo ga ostavili u ciljnom grafu.
    vector<vector<int>> h(r + m, vector<int>(r + m, 0));
    int                 novi = r;
    for(int u = 0; u < n; u++) {
        for(int v = u + 1; v < n; v++) {
            if(g[u][v] == 1) {
                int x = nova_oznaka[u];
                int y = nova_oznaka[v];

                h[x][y] = h[y][x] = 1;
                h[novi][x] = h[x][novi] = 1;
                h[novi][y] = h[y][novi] = 1;

                novi++;
            }
        }
    }

    return h;
}

int main() {
    vector<vector<int>> g;
    int                 k;
    if(!ucitaj_graf(g, 20) || !(cin >> k) || k < 0 || k > (int)g.size() || !kraj_ulaza())
        return neispravan_ulaz();
    vector<vector<int>> h = pokrivac_u_dominirajuci(g);
    ispisi_graf(h, k);
}
