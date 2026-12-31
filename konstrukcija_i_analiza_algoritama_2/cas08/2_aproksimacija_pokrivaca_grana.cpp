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

vector<int> priblizni_pokrivac(const vector<vector<int>>& g) {
    int         n = (int)g.size();
    vector<int> uparen(n, 0), pokrivac;
    // TODO 1. Obiđi sve u<v u propisanom leksikografskom redosledu.
    // TODO 2. Ako grana postoji i OBA kraja su neuparena, izaberi je.
    //         Obeleži oba kraja i oba dodaj u pokrivac.
    // TODO 3. Vrati pokrivac. Ne traži uparivanje najveće kardinalnosti;
    //         dovoljno je da na kraju ne može da se doda još jedna grana.

    for(int u = 0; u < n; u++) {
        for(int v = u + 1; v < n; v++) {
            if(g[u][v] == 1 && uparen[u] == 0 && uparen[v] == 0) {
                uparen[u] = 1;
                uparen[v] = 1;
                pokrivac.push_back(u);
                pokrivac.push_back(v);
            }
        }
    }

    return pokrivac;
}

int main() {
    vector<vector<int>> g;
    if(!ucitaj_graf(g) || !kraj_ulaza())
        return neispravan_ulaz();
    vector<int> rezultat = priblizni_pokrivac(g);
    sort(rezultat.begin(), rezultat.end());
    cout << rezultat.size() << '\n';
    for(int i = 0; i < (int)rezultat.size(); i++) {
        if(i)
            cout << ' ';
        cout << rezultat[i];
    }
    cout << '\n';
}
