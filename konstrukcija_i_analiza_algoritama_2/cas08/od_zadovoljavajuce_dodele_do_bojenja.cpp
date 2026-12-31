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

// Provera sertifikata iz prve vezbe.
bool ispravna_dodela(int n, const vector<vector<int>>& formula, const vector<int>& vrednost) {
    if((int)vrednost.size() != n)
        return false;
    for(int i = 0; i < n; i++) {
        if(vrednost[i] != 0 && vrednost[i] != 1)
            return false;
    }
    for(int c = 0; c < (int)formula.size(); c++) {
        bool zadovoljena = false;
        for(int j = 0; j < 3; j++) {
            int  l     = formula[c][j];
            bool tacan = vrednost[abs(l) - 1] == 1;
            if(l < 0)
                tacan = !tacan;
            if(tacan)
                zadovoljena = true;
        }
        if(!zadovoljena)
            return false;
    }
    return true;
}

vector<int> prosiri_dodelu(int n, const vector<vector<int>>& formula, const vector<int>& vrednost) {
    // TODO 1. Pozovi datu ispravna_dodela. Ako ne prodje, vrati prazan vektor.
    if(!ispravna_dodela(n, formula, vrednost)) {
        return {};
    }

    // TODO 2. Napravi boja duzine 3+2*n+6*m. Fiksiraj T=0, F=1, A=2.
    // Pozitivan literal boji T ako je promenljiva 1, inace F; negacija obrnuto.
    int         m = formula.size();
    vector<int> boja(3 + 2 * n + 6 * m);
    boja[0] = 0;
    boja[1] = 1;
    boja[2] = 2;

    // TODO 3. U svakoj klauzi izaberi jedan tacan literal (npr. prvi).
    // Njegov O oboji F, druga dva O oboji A.
    // Njegov I oboji A; preostala dva I oboji T i F, po jedan svakom.
    // Numeracija O/I ista je kao u prethodnom zadatku.

    for(int i = 1; i <= n; i++) {
        int x  = cvor_literala(i);
        int nx = cvor_literala(-i);

        if(vrednost[i - 1] == 1) {
            boja[x]  = 0;
            boja[nx] = 1;
        } else {
            boja[x]  = 1;
            boja[nx] = 0;
        }
    }

    for(int c = 0; c < m; c++) {
        int izabrani = -1;
        for(int j = 0; j < 3; j++) {
            int  l     = formula[c][j];
            bool tacan = vrednost[abs(l) - 1] == 1;

            if(l < 0) {
                tacan = !tacan;
            }

            if(tacan && izabrani == -1) {
                izabrani = j;
            }
        }

        int pocetak      = 3 + 2 * n + 6 * c;
        int sledeca_boja = 0;

        for(int j = 0; j < 3; j++) {
            if(j == izabrani) {
                boja[pocetak + j]     = 1;
                boja[pocetak + 3 + j] = 2;
            } else {
                boja[pocetak + j]     = 2;
                boja[pocetak + 3 + j] = sledeca_boja;
                sledeca_boja++;
            }
        }
    }

    // TODO 4. Vrati bojenje. Ne trazi novu dodelu ako data nije dobra.
    return boja;
}

int main() {
    int                 n;
    vector<vector<int>> formula;
    vector<int>         vrednost;
    if(!ucitaj_3sat(n, formula) || !ucitaj_niz(n, vrednost) || !kraj_ulaza())
        return neispravan_ulaz();
    vector<int> boja = prosiri_dodelu(n, formula, vrednost);
    if(boja.empty()) {
        cout << "NE\n";
        return 0;
    }
    Graf g     = napravi_graf(n, formula);
    bool dobro = ispravno_bojenje(g, boja) && ispravna_dodela(n, formula, vrednost);
    if(dobro) {
        for(int i = 1; i <= n; i++) {
            int trazena = vrednost[i - 1] ? boja[0] : boja[1];
            if(boja[cvor_literala(i)] != trazena)
                dobro = false;
        }
    }
    cout << (dobro ? "DA" : "NEISPRAVNO_BOJENJE") << '\n';
    cerr << "Vraceno bojenje (redom po indeksima cvorova):";
    for(int i = 0; i < (int)boja.size(); i++)
        cerr << ' ' << boja[i];
    cerr << '\n';
}
