#include <iostream>
#include <vector>
#include <utility>
#include <algorithm>
#include <string>
#include <cstdlib>
using namespace std;

// Ucitavanje i ispis su dati. Dopuni samo oznacenu funkciju.
int neispravan_ulaz() {
    cout << "NEISPRAVAN_ULAZ\n";
    return 0;
}
bool kraj_ulaza() {
    string visak;
    return !(cin >> visak);
}

struct Graf {
    int                    broj_cvorova;
    vector<pair<int, int>> grane;
};

// 0=T, 1=F, 2=A. Pozitivan i negativan literal imaju susedne indekse.
int cvor_literala(int literal) {
    int i = abs(literal);
    if(literal > 0)
        return 3 + 2 * (i - 1);
    return 3 + 2 * (i - 1) + 1;
}
void dodaj_granu(Graf& g, int u, int v) {
    g.grane.push_back(make_pair(u, v));
}

bool ucitaj_graf(Graf& g) {
    int m;
    if(!(cin >> g.broj_cvorova >> m) || g.broj_cvorova < 0 || g.broj_cvorova > 300 || m < 0 ||
       m > 2000)
        return false;
    g.grane.clear();
    for(int i = 0; i < m; i++) {
        int u, v;
        if(!(cin >> u >> v) || u < 0 || v < 0 || u >= g.broj_cvorova || v >= g.broj_cvorova ||
           u == v)
            return false;
        dodaj_granu(g, u, v);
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

bool proveri_bojenje(const Graf& g, const vector<int>& boja) {
    // TODO 1. Vektor boja mora imati tacno g.broj_cvorova elemenata.
    if(boja.size() != g.broj_cvorova) {
        return false;
    }

    // TODO 2. Proveri SVE cvorove: boja mora biti 0, 1 ili 2.
    //         Ovo ukljucuje izolovane cvorove koji nemaju nijednu granu.
    for(int i = 0; i < boja.size(); i++) {
        if(boja[i] < 0 || boja[i] > 2) {
            return false;
        }
    }

    // TODO 3. Za svaku granu g.grane[i] uzmi .first i .second.
    //         Ako su boje krajeva jednake, vrati false.
    for(const auto& grana: g.grane) {
        int u = grana.first;
        int v = grana.second;

        if(boja[u] == boja[v]) {
            return false;
        }
    }

    // TODO 4. Ako nijedna provera nije pala, vrati true.
    // Ne menjaj ponudjeno bojenje i ne trazi novo.
    return true;
}

int main() {
    Graf        g;
    vector<int> boja;
    if(!ucitaj_graf(g) || !ucitaj_boje(g.broj_cvorova, boja) || !kraj_ulaza())
        return neispravan_ulaz();
    cout << (proveri_bojenje(g, boja) ? "DA" : "NE") << '\n';
}
