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

// U ovom primeru: n m, pa tacno tri literala po klauzi.
// NEMA dodatnog broja 3 ispred klauze. Literal -i znaci negaciju x_i.
bool ucitaj_3sat(int& n, vector<vector<int>>& formula) {
    int m;
    if(!(cin >> n >> m) || n < 0 || n > 30 || m < 0 || m > 30)
        return false;
    formula.assign(m, vector<int>(3));
    for(int c = 0; c < m; c++) {
        for(int j = 0; j < 3; j++) {
            int l;
            if(!(cin >> l) || l == 0 || l < -n || l > n)
                return false;
            formula[c][j] = l;
        }
    }
    return true;
}
bool ucitaj_niz(int n, vector<int>& a) {
    a.resize(n);
    for(int i = 0; i < n; i++)
        if(!(cin >> a[i]))
            return false;
    return true;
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

// Vec napisana konstrukcija iz trece programske vezbe.
// Novi cvorovi razlicitih klauza uvek imaju razlicite indekse.
Graf napravi_graf(int n, const vector<vector<int>>& formula) {
    Graf g;
    int  m         = (int)formula.size();
    g.broj_cvorova = 3 + 2 * n + 6 * m;
    dodaj_granu(g, 0, 1);
    dodaj_granu(g, 1, 2);
    dodaj_granu(g, 2, 0);
    for(int i = 1; i <= n; i++) {
        int x = cvor_literala(i), nx = cvor_literala(-i);
        dodaj_granu(g, x, nx);
        dodaj_granu(g, x, 2);
        dodaj_granu(g, nx, 2);
    }
    for(int c = 0; c < m; c++) {
        int pocetak = 3 + 2 * n + 6 * c;
        for(int j = 0; j < 3; j++) {
            int o = pocetak + j, unutra = pocetak + 3 + j;
            dodaj_granu(g, o, 0);
            dodaj_granu(g, o, cvor_literala(formula[c][j]));
            dodaj_granu(g, o, unutra);
        }
        dodaj_granu(g, pocetak + 3, pocetak + 4);
        dodaj_granu(g, pocetak + 4, pocetak + 5);
        dodaj_granu(g, pocetak + 5, pocetak + 3);
    }
    return g;
}

// Provera sertifikata iz druge vezbe; ne trazi drugo bojenje.
bool ispravno_bojenje(const Graf& g, const vector<int>& boja) {
    if((int)boja.size() != g.broj_cvorova)
        return false;
    for(int v = 0; v < g.broj_cvorova; v++) {
        if(boja[v] < 0 || boja[v] > 2)
            return false;
    }
    for(int i = 0; i < (int)g.grane.size(); i++) {
        int u = g.grane[i].first, v = g.grane[i].second;
        if(boja[u] == boja[v])
            return false;
    }
    return true;
}

bool izdvoji_dodelu(int n, const Graf& g, const vector<int>& boja, vector<int>& vrednost) {
    vrednost.clear();
    // TODO 1. Pozovi datu ispravno_bojenje(g,boja). Ako ne prodje, vrati false.
    //         Mora se proveriti CELO bojenje, ukljucujuci pomocne cvorove.
    if(!ispravno_bojenje(g, boja)) {
        return false;
    }

    // TODO 2. Zapamti boju osnovnog cvora T: to je boja[0].
    //         Nemoj pretpostaviti da je njen broj 0!
    int bojaT = boja[0];

    // TODO 3. Za i=1,...,n procitaj boju cvora cvor_literala(i).
    //         Ako je jednaka boji T, dodaj 1 u vrednost; inace dodaj 0.
    // U pravilnom bojenju tog grafa literal moze biti samo T ili F.

    for(int i = 1; i <= n; i++) {
        int x = cvor_literala(i);
        if(boja[x] == bojaT) {
            vrednost.push_back(1);
        } else {
            vrednost.push_back(0);
        }
    }

    // TODO 4. Vrati true. Ne resavaj formulu trazenjem druge dodele.
    return true;
}

int main() {
    int                 n;
    vector<vector<int>> formula;
    vector<int>         boja, vrednost;
    if(!ucitaj_3sat(n, formula))
        return neispravan_ulaz();
    Graf g = napravi_graf(n, formula);
    if(!ucitaj_niz(g.broj_cvorova, boja) || !kraj_ulaza())
        return neispravan_ulaz();
    if(!izdvoji_dodelu(n, g, boja, vrednost)) {
        cout << "NE\n";
        return 0;
    }
    if((int)vrednost.size() != n) {
        cout << "NEISPRAVNA_DODELA\n";
        return 0;
    }
    cout << "DA\n";
    for(int i = 0; i < n; i++) {
        if(i)
            cout << ' ';
        cout << vrednost[i];
    }
    cout << '\n';
}
