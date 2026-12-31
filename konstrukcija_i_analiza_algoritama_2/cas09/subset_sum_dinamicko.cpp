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

bool ucitaj_brojeve(vector<int>& a, int& T) {
    int n;
    if(!(cin >> n >> T))
        return false;
    if(n < 0 || n > 60 || T < 0 || T > 200000)
        return false;

    a.resize(n);
    for(int& x: a)
        if(!(cin >> x) || x < 1 || x > 1000000)
            return false;
    return kraj_ulaza();
}

int najveci_zbir(const vector<int>& a, int T) {
    vector<bool> moze(T + 1, false);
    moze[0] = true; // Prazan podskup.

    for(int broj: a) {
        // TODO 1: Pregledaj zbirove od T nanize do broj.
        // Ako je zbir - broj dostizan, oznaci da je i zbir dostizan.
        // Zadrzi sve zbirove koje smo vec mogli da dobijemo.
        for(int zbir = T; zbir >= broj; zbir--) {
            if(moze[zbir - broj]) {
                moze[zbir] = true;
            }
        }
    }

    // TODO 2: Od T nanize potrazi i vrati prvi dostizan zbir.
    // Ako nema pozitivnog dostiznog zbira, ostaje prazan podskup.
    for(int i = T; i >= 0; i--) {
        if(moze[i]) {
            return i;
        }
    }

    return 0;
}

int main() {
    vector<int> a;
    int         T;
    if(!ucitaj_brojeve(a, T))
        return neispravan_ulaz();
    cout << najveci_zbir(a, T) << '\n';
}
