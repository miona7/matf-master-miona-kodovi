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

vector<vector<int>> komplement(const vector<vector<int>>& g) {
    int                 n = (int)g.size();
    vector<vector<int>> h(n, vector<int>(n, 0));
    // TODO 1. Obiđi svaki par različitih čvorova u<v.
    // TODO 2. Grana u h postoji tačno kada NE postoji u g.
    // TODO 3. Upiši simetrično h[u][v] i h[v][u]; dijagonala ostaje0.
    for(int u = 0; u < n; u++) {
        for(int v = u + 1; v < n; v++) {
            if(g[u][v] != 1) {
                h[u][v] = 1;
                h[v][u] = 1;
            }
        }
    }

    // Ne uklanjamo čvorove i ne biramo kliku u ovoj funkciji.
    return h;
}

int main() {
    vector<vector<int>> g;
    int                 k;
    if(!ucitaj_graf(g, 50) || !(cin >> k) || k < 0 || k > (int)g.size() || !kraj_ulaza())
        return neispravan_ulaz();
    vector<vector<int>> h = komplement(g);
    ispisi_graf(h, (int)g.size() - k);
}
