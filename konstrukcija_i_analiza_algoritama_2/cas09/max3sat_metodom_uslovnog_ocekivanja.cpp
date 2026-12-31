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
    // Ako jos nema tacnog literala, broj neodredjenih je 0, 1, 2 ili 3.
    const int doprinos[] = {0, 4, 6, 7};
    long long ukupno     = 0;

    for(const vector<int>& klauzula: klauzule) {
        bool vec_tacna    = false;
        int  neodredjenih = 0;

        for(int literal: klauzula) {
            // I 3 i -3 se odnose na promenljivu sa indeksom 2.
            int v = vrednost[abs(literal) - 1];
            if(v == -1)
                neodredjenih++;
            if(literal > 0 && v == 1)
                vec_tacna = true;
            if(literal < 0 && v == 0)
                vec_tacna = true;
        }

        if(vec_tacna)
            ukupno += 8;
        else
            ukupno += doprinos[neodredjenih];
    }
    return ukupno;
}

vector<int> dodeli_vrednosti(int n, const vector<vector<int>>& klauzule) {
    vector<int> vrednost(n, -1);

    for(int i = 0; i < n; i++) {
        vrednost[i] = 0;
        // TODO 1: Sacuvaj rezultat ocekivanje8(klauzule, vrednost)
        // u promenljivoj e0. Funkcija je vec data.
        long long e0 = ocekivanje8(klauzule, vrednost);

        // TODO 2: Upisi 1 na isto mesto i izracunaj e1.
        vrednost[i]  = 1;
        long long e1 = ocekivanje8(klauzule, vrednost);

        // TODO 3: Zadrzi bolji izbor. Pri jednakosti upisi 0.
        vrednost[i] = (e0 >= e1) ? 0 : 1;
        // Menjaj samo vrednost[i]. Sledece promenljive ostaju -1.
    }

    return vrednost;
}

int main() {
    int                 n;
    vector<vector<int>> klauzule;
    if(!ucitaj_formulu(n, klauzule) || !kraj_ulaza())
        return neispravan_ulaz();

    vector<int> vrednost = dodeli_vrednosti(n, klauzule);
    if((int)vrednost.size() != n)
        return neispravan_rezultat();
    for(int v: vrednost)
        if(v != 0 && v != 1)
            return neispravan_rezultat();

    for(int v: vrednost)
        cout << v << ' ';
    cout << '\n' << ocekivanje8(klauzule, vrednost) / 8 << '\n';
}
