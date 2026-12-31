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

pair<long long, long long> ocekivani_broj(int n) {
    // Za prvi list sigurno bacamo novcic. Zbir je zasad 1/1.
    long long brojilac = 1, imenilac = 1;

    for(int j = 2; j <= n; j++) {
        // TODO 1: Udvostruci imenilac i brojilac postojeceg zbira.
        imenilac *= 2;
        brojilac *= 2;
        // TODO 2: Dodaj 1 u brojilac za novo bacanje.
        brojilac += 1;
    }
    return {brojilac, imenilac};
}

int main() {
    int n;
    if(!(cin >> n) || n < 1 || n > 40 || !kraj_ulaza())
        return neispravan_ulaz();

    pair<long long, long long> rezultat = ocekivani_broj(n);
    cout << rezultat.first << ' ' << rezultat.second << '\n';
}
