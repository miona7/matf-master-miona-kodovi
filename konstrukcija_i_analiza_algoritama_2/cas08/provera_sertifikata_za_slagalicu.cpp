#include <iostream>
#include <vector>
#include <string>
#include <cstdlib>
using namespace std;

struct Puzzle {
    int                 redovi, kolone;
    vector<vector<int>> polje; // 0 prazno, 1 crveno, 2 plavo
};

int neispravan_ulaz() {
    cout << "NEISPRAVAN_ULAZ\n";
    return 0;
}

bool kraj_ulaza() {
    string visak;
    return !(cin >> visak);
}

bool ucitaj_formulu(int& n, vector<vector<int>>& formula) {
    int m;
    if(!(cin >> n >> m) || n < 0 || n > 20 || m < 0 || m > 20)
        return false;
    formula.clear();
    for(int c = 0; c < m; c++) {
        int k;
        if(!(cin >> k) || k < 0 || k > 30)
            return false;
        vector<int> klauza(k);
        for(int j = 0; j < k; j++) {
            int l;
            if(!(cin >> l) || l == 0 || l < -n || l > n)
                return false;
            klauza[j] = l;
        }
        formula.push_back(klauza);
    }
    return true;
}

bool ucitaj_vrednosti(int n, vector<int>& a) {
    a.resize(n);
    for(int i = 0; i < n; i++)
        if(!(cin >> a[i]))
            return false;
    return true;
}

bool ucitaj_tablu(Puzzle& p) {
    if(!(cin >> p.redovi >> p.kolone) || p.redovi < 1 || p.redovi > 20 || p.kolone < 1 ||
       p.kolone > 20)
        return false;
    p.polje.assign(p.redovi, vector<int>(p.kolone));
    for(int r = 0; r < p.redovi; r++)
        for(int c = 0; c < p.kolone; c++) {
            if(!(cin >> p.polje[r][c]) || p.polje[r][c] < 0 || p.polje[r][c] > 2)
                return false;
        }
    return true;
}

bool proveri_slagalicu(const Puzzle& p, const vector<vector<int>>& ostaje) {
    // TODO 1. Proveri dimenzije maske i da su njene vrednosti samo 0 ili 1.
    if(ostaje.size() != p.redovi) {
        return false;
    }

    // TODO 2. Ako ostaje[r][c]==1, na polju p.polje[r][c] mora vec biti kamen.
    // Nije dozvoljeno dodavanje niti promena boje kamena.

    // TODO 3. U svakom redu mora ostati bar jedan kamen.
    // TODO 4. Pamti prvu zadrzanu boju svake kolone.
    // Svaki naredni zadrzani kamen u toj koloni mora imati istu boju.
    // Prazne kolone su dozvoljene.

    vector<int> boja_kolone(p.kolone, 0);
    for(int r = 0; r < p.redovi; r++) {
        if(ostaje[r].size() != p.kolone) {
            return false;
        }

        bool neprazan = false;
        for(int c = 0; c < p.kolone; c++) {
            if(ostaje[r][c] != 0 && ostaje[r][c] != 1) {
                return false;
            }
            if(ostaje[r][c] == 0) {
                continue;
            }
            int boja = p.polje[r][c];
            if(boja == 0) {
                return false;
            }

            neprazan = true;
            if(boja_kolone[c] == 0) {
                boja_kolone[c] = boja;
            } else if(boja_kolone[c] != boja) {
                return false;
            }
        }

        if(!neprazan) {
            return false;
        }
    }

    return true;
}

int main() {
    Puzzle p;
    if(!ucitaj_tablu(p))
        return neispravan_ulaz();
    vector<vector<int>> ostaje(p.redovi, vector<int>(p.kolone));
    for(int r = 0; r < p.redovi; r++)
        for(int c = 0; c < p.kolone; c++)
            if(!(cin >> ostaje[r][c]))
                return neispravan_ulaz();
    if(!kraj_ulaza())
        return neispravan_ulaz();
    cout << (proveri_slagalicu(p, ostaje) ? "DA" : "NE") << '\n';
}
