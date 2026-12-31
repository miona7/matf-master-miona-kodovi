#include <iostream>
#include <vector>
#include <algorithm>
#include <utility>
#include <string>
#include <cstdlib>
using namespace std;

// Ucitavanje i ispis su pripremljeni. Dopuni funkciju iz zadatka.
int neispravan_ulaz() {
    cout << "NEISPRAVAN_ULAZ\n";
    return 0;
}

int neispravan_rezultat() {
    cout << "NEISPRAVAN_REZULTAT\n";
    return 0;
}

bool kraj_ulaza() {
    string visak;
    if(cin >> visak)
        return false;
    return true;
}

bool ucitaj_formulu(int& n, vector<vector<int>>& klauzule) {
    int m;
    if(!(cin >> n >> m))
        return false;
    if(n < 0 || n > 40 || m < 0 || m > 150)
        return false;

    klauzule.assign(m, vector<int>(3));
    for(vector<int>& klauzula: klauzule) {
        vector<bool> vidjen(n + 1, false);
        for(int& literal: klauzula) {
            if(!(cin >> literal))
                return false;
            if(literal == 0 || literal < -n || literal > n)
                return false;

            // Na primer, 3 i -3 odnose se na istu promenljivu.
            int x = abs(literal);
            if(vidjen[x])
                return false;
            vidjen[x] = true;
        }
    }
    return true;
}

long long ocekivanje8(const vector<vector<int>>& klauzule, const vector<int>& vrednost) {
    const int doprinos[] = {0, 4, 6, 7};
    long long ukupno     = 0;

    for(const vector<int>& klauzula: klauzule) {
        bool vec_tacna    = false;
        int  neodredjenih = 0;

        for(int literal: klauzula) {
            int v = vrednost[abs(literal) - 1];
            // TODO 1: Prebroj promenljive za koje je v == -1.
            if(v == -1) {
                neodredjenih++;
            }

            // TODO 2: Postavi vec_tacna ako je pozitivan literal
            // sa v == 1 ili negativan literal sa v == 0.

            if((literal > 0 && v == 1) || (literal < 0 && v == 0)) {
                vec_tacna = true;
            }
        }

        // TODO 3: Dodaj 8 ako je klauzula vec tacna.
        // Inace uzmi doprinos iz tabele po broju neodredjenih.

        if(vec_tacna) {
            ukupno += 8;
        } else {
            ukupno += doprinos[neodredjenih];
        }
    }
    return ukupno;
}

int main() {
    int                 n;
    vector<vector<int>> klauzule;
    if(!ucitaj_formulu(n, klauzule))
        return neispravan_ulaz();

    vector<int> vrednost(n);
    for(int& v: vrednost)
        if(!(cin >> v) || v < -1 || v > 1)
            return neispravan_ulaz();

    if(!kraj_ulaza())
        return neispravan_ulaz();
    cout << ocekivanje8(klauzule, vrednost) << '\n';
}
