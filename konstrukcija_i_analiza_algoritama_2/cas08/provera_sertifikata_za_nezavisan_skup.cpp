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
    string visak;
    return !(cin >> visak);
}

bool ucitaj_graf(Graf& g) {
    int m;
    if(!(cin >> g.broj_cvorova >> m) || g.broj_cvorova < 0 || g.broj_cvorova > 30 || m < 0 ||
       m > 435)
        return false;
    g.grane.clear();
    for(int i = 0; i < m; i++) {
        int u, v;
        if(!(cin >> u >> v) || u < 0 || v < 0 || u >= g.broj_cvorova || v >= g.broj_cvorova ||
           u == v)
            return false;
        if(u > v)
            swap(u, v);
        g.grane.push_back(make_pair(u, v));
    }
    sort(g.grane.begin(), g.grane.end());
    for(int i = 1; i < m; i++)
        if(g.grane[i] == g.grane[i - 1])
            return false;
    return true;
}

bool ucitaj_k(int& k) {
    return (cin >> k) && k >= 0 && k <= 31;
}

bool ucitaj_skup(vector<int>& skup) {
    int r;
    if(!(cin >> r) || r < 0 || r > 60)
        return false;
    skup.resize(r);
    for(int i = 0; i < r; i++)
        if(!(cin >> skup[i]))
            return false;
    return true;
}

bool proveri_nezavisan(const Graf& g, int k, const vector<int>& skup) {
    if(skup.size() != g.broj_cvorova) {
        return false;
    }

    // TODO 1. Napravi oznake izabran za svih n cvorova.
    // Za svaki element skupa proveri indeks i odbaci ponavljanje.
    vector<bool> izabran(g.broj_cvorova, false);
    for(int i = 0; i < skup.size(); i++) {
        if(skup[i] < 0 || skup[i] >= g.broj_cvorova || izabran[skup[i]]) {
            return false;
        }
        izabran[skup[i]] = true;
    }

    // TODO 2. Skup mora imati NAJMANJE k elemenata, ne nuzno tacno k.
    if(skup.size() < k) {
        return false;
    }

    // TODO 3. Proveri svaku granu. Ako su oba kraja izabrana, vrati false.
    for(const auto& [u, v]: g.grane) {
        if(izabran[u] && izabran[v]) {
            return false;
        }
    }

    // TODO 4. Inace vrati true. Prazan skup je dozvoljen za k=0.
    // Ne enumerisi sve podskupove: sertifikat je vec dat.
    return true;
}

int main() {
    Graf        g;
    int         k;
    vector<int> skup;
    if(!ucitaj_graf(g) || !ucitaj_k(k) || !ucitaj_skup(skup) || !kraj_ulaza())
        return neispravan_ulaz();
    cout << (proveri_nezavisan(g, k, skup) ? "DA" : "NE") << '\n';
}
