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

Graf svedi_na_bojenje(int n, const vector<vector<int>>& formula) {
    Graf g;
    // TODO 1. Postavi broj cvorova na 3 + 2*n + 6*m, gde je m broj klauza.
    // Osnovni cvorovi: T=0, F=1, A=2. Dodaj sve tri grane njihovog trougla.
    int m = formula.size();
    int T = 0;
    int F = 1;
    int A = 2;

    g.broj_cvorova = 3 + 2 * n + 6 * m;

    dodaj_granu(g, T, F);
    dodaj_granu(g, T, A);
    dodaj_granu(g, A, F);

    // TODO 2. Za i=1,...,n nadji x=cvor_literala(i), nx=cvor_literala(-i).
    // Dodaj x--nx, x--A i nx--A.
    for(int i = 1; i <= n; i++) {
        int x  = cvor_literala(i);
        int nx = cvor_literala(-i);

        dodaj_granu(g, x, nx);
        dodaj_granu(g, x, A);
        dodaj_granu(g, nx, A);
    }

    // TODO 3. Za klauzu c (indeks od 0) uzmi pocetak=3+2*n+6*c.
    // O1,O2,O3 su pocetak,pocetak+1,pocetak+2.
    // I1,I2,I3 su pocetak+3,pocetak+4,pocetak+5.
    // Za j=0,1,2 dodaj O_j--T, O_j--cvor_literala(formula[c][j]), O_j--I_j.
    // Dodaj i sve tri grane unutrasnjeg trougla I1,I2,I3.
    // Funkcija dodaj_granu(g,u,v) je vec data. Ne resavaj formulu!

    for(int c = 0; c < formula.size(); c++) {
        int pocetak = 3 + 2 * n + 6 * c;

        for(int j = 0; j < 3; j++) {
            dodaj_granu(g, pocetak + j, T);

            int cvor = cvor_literala(formula[c][j]);
            dodaj_granu(g, pocetak + j, cvor);

            dodaj_granu(g, pocetak + j, pocetak + j + 3);
        }

        dodaj_granu(g, pocetak + 3, pocetak + 4);
        dodaj_granu(g, pocetak + 4, pocetak + 5);
        dodaj_granu(g, pocetak + 3, pocetak + 5);
    }

    return g;
}

// Kanonski ispis: sortira grane, ali ih ne dodaje, ne brise i ne popravlja.
void ispisi_graf(Graf g) {
    if(g.broj_cvorova < 0 || g.broj_cvorova > 1000) {
        cout << "NEISPRAVAN_REZULTAT\n";
        return;
    }
    for(int i = 0; i < (int)g.grane.size(); i++) {
        int& u = g.grane[i].first;
        int& v = g.grane[i].second;
        if(u < 0 || v < 0 || u >= g.broj_cvorova || v >= g.broj_cvorova || u == v) {
            cout << "NEISPRAVAN_REZULTAT\n";
            return;
        }
        if(u > v)
            swap(u, v);
    }
    sort(g.grane.begin(), g.grane.end());
    cout << g.broj_cvorova << ' ' << g.grane.size() << '\n';
    for(int i = 0; i < (int)g.grane.size(); i++) {
        cout << g.grane[i].first << ' ' << g.grane[i].second << '\n';
    }
}
int main() {
    int                 n;
    vector<vector<int>> formula;
    if(!ucitaj_3sat(n, formula) || !kraj_ulaza())
        return neispravan_ulaz();
    ispisi_graf(svedi_na_bojenje(n, formula));
}
