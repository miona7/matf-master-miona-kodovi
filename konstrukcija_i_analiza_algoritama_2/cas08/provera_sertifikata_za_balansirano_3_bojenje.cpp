#include <iostream>
#include <vector>
#include <utility>
#include <algorithm>
#include <string>
using namespace std;

struct Graf {
    int                    broj_cvorova;
    vector<pair<int, int>> grane;
};

int neispravan_ulaz() {
    cout << "NEISPRAVAN_ULAZ\n";
    return 0;
}

bool kraj_ulaza() {
    string x;
    return !(cin >> x);
}

bool ucitaj_graf(Graf& g, int najvise) {
    int m;
    if(!(cin >> g.broj_cvorova >> m))
        return false;
    int n = g.broj_cvorova;
    if(n < 0 || n > najvise || m < 0 || m > 8100)
        return false;
    vector<vector<int>> vidjena(n, vector<int>(n, 0));
    g.grane.clear();
    for(int i = 0; i < m; i++) {
        int u, v;
        if(!(cin >> u >> v) || u < 0 || v < 0 || u >= n || v >= n || u == v)
            return false;
        if(u > v)
            swap(u, v);
        if(!vidjena[u][v]) {
            vidjena[u][v] = 1;
            g.grane.push_back(make_pair(u, v));
        }
    }
    return true;
}

bool ucitaj_boje(int n, vector<int>& boja) {
    boja.resize(n);
    for(int i = 0; i < n; i++)
        if(!(cin >> boja[i]))
            return false;
    return true;
}

bool proveri_balansirano(const Graf& g, const vector<int>& boja) {
    // TODO 1. Broj cvorova n mora biti deljiv sa 3, a niz mora imati n boja.
    if(g.broj_cvorova % 3 != 0 || boja.size() != g.broj_cvorova) {
        return false;
    }
    // TODO 2. Svaka boja mora biti 0,1 ili 2. Prebroj pojavljivanja svake.
    for(int i = 0; i < boja.size(); i++) {
        if(boja[i] < 0 || boja[i] > 2) {
            return false;
        }
    }

    // TODO 3. Sve tri brojnosti moraju biti n/3.
    vector<int> boje(3, 0);

    for(int i = 0; i < boja.size(); i++) {
        boje[boja[i] % 3]++;
    }

    for(int i = 0; i < boje.size(); i++) {
        if(boje[i] != g.broj_cvorova / 3) {
            return false;
        }
    }

    // TODO 4. Proveri SVE grane: boje krajeva moraju biti razlicite.
    // Samo pravilnost ili samo balans nisu dovoljni.
    for(const auto& [u, v]: g.grane) {
        if(boja[u] == boja[v]) {
            return false;
        }
    }

    return true;
}

int main() {
    Graf        g;
    vector<int> boja;
    if(!ucitaj_graf(g, 90) || !ucitaj_boje(g.broj_cvorova, boja) || !kraj_ulaza())
        return neispravan_ulaz();
    cout << (proveri_balansirano(g, boja) ? "DA" : "NE") << '\n';
}
