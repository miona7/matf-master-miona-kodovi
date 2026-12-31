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

bool ucitaj_skupove(int& u, vector<vector<int>>& skupovi) {
    int m;
    if(!(cin >> u >> m))
        return false;
    if(u < 0 || u > 60 || m < 0 || m > 60)
        return false;

    skupovi.resize(m);
    for(vector<int>& skup: skupovi) {
        int k;
        if(!(cin >> k) || k < 0 || k > u)
            return false;
        skup.resize(k);
        vector<bool> vidjen(u, false);
        for(int& x: skup) {
            if(!(cin >> x) || x < 0 || x >= u)
                return false;
            if(vidjen[x])
                return false;
            vidjen[x] = true;
        }
    }
    return true;
}

bool proveri_pokrivanje(int u, const vector<vector<int>>& skupovi, const vector<int>& izbor) {
    int          m = skupovi.size();
    vector<bool> koriscen(m, false);
    vector<bool> pokriven(u, false);

    for(int i: izbor) {
        // TODO 1: Vrati false ako i nije u opsegu od 0 do m-1.
        // Zatim odbij ponovljeni indeks i oznaci i kao koriscen.
        if(i < 0 || i >= m || koriscen[i]) {
            return false;
        }

        koriscen[i] = true;

        // TODO 2: Oznaci svaki element x iz skupovi[i] kao pokriven.
        // Razliciti skupovi mogu imati zajednicke elemente.

        for(int x: skupovi[i]) {
            pokriven[x] = true;
        }
    }

    // TODO 3: Vrati false ako neki x iz univerzuma nije pokriven.
    // Ako su svi pokriveni, vrati true umesto privremenog false.

    for(int x = 0; x < u; x++) {
        if(!pokriven[x]) {
            return false;
        }
    }

    return true;
}

int main() {
    int                 u, k;
    vector<vector<int>> skupovi;
    if(!ucitaj_skupove(u, skupovi))
        return neispravan_ulaz();
    if(!(cin >> k) || k < 0 || k > 200)
        return neispravan_ulaz();

    vector<int> izbor(k);
    for(int& i: izbor)
        if(!(cin >> i))
            return neispravan_ulaz();

    if(!kraj_ulaza())
        return neispravan_ulaz();
    if(proveri_pokrivanje(u, skupovi, izbor))
        cout << "DA\n";
    else
        cout << "NE\n";
}
