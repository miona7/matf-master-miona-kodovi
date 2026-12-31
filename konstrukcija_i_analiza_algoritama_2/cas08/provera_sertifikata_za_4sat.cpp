#include <iostream>
#include <vector>
#include <string>
#include <cstdlib>
using namespace std;

// Ucitavanje i ispis su napisani. Dopuni samo oznacenu funkciju.
int neispravan_ulaz() {
    cout << "NEISPRAVAN_ULAZ\n";
    return 0;
}
bool kraj_ulaza() {
    string visak;
    return !(cin >> visak);
}

// Ulaz: n m, pa m klauza sa tacno sirina literala.
// Nema broja duzine ispred klauze. Literal -i oznacava negaciju x_i.
bool ucitaj_formulu(int& n, vector<vector<int>>& formula, int sirina, int najveci_n,
                    int najveci_m) {
    int m;
    if(!(cin >> n >> m) || n < 0 || n > najveci_n || m < 0 || m > najveci_m)
        return false;
    formula.assign(m, vector<int>(sirina));
    for(int c = 0; c < m; c++) {
        for(int j = 0; j < sirina; j++) {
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

bool proveri_4sat(int n, const vector<vector<int>>& formula, const vector<int>& vrednost) {
    // TODO 1. Proveri da je dato n vrednosti i da je svaka 0 ili 1.
    if(vrednost.size() != n) {
        return false;
    }

    for(int v: vrednost) {
        if(v != 0 && v != 1) {
            return false;
        }
    }

    // TODO 2. Za svaku klauzu proveri SVA CETIRI literala.
    // Za l>0 citaj vrednost[l-1]; za l<0 negiraj vrednost[-l-1].

    // TODO 3. Ako su sva cetiri netacna, vrati false.
    // TODO 4. Kada sve klauze prodju, vrati true.

    for(auto klauza: formula) {
        bool klauza_je_tacna = false;
        for(auto l: klauza) {
            int  ind              = abs(l) - 1;
            bool literal_je_tacan = (vrednost[ind] == 1);
            if(l < 0) {
                literal_je_tacan = !literal_je_tacan;
            }

            if(literal_je_tacan) {
                klauza_je_tacna = true;
            }
        }
        if(!klauza_je_tacna) {
            return false;
        }
    }

    // Ne zaboravi praznu formulu i promenljive koje se ne pojavljuju.
    return true;
}

int main() {
    int                 n;
    vector<vector<int>> formula;
    vector<int>         vrednost;
    if(!ucitaj_formulu(n, formula, 4, 31, 60) || !ucitaj_niz(n, vrednost) || !kraj_ulaza())
        return neispravan_ulaz();
    cout << (proveri_4sat(n, formula, vrednost) ? "DA" : "NE") << '\n';
}
