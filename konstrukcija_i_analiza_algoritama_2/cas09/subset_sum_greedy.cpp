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

bool ucitaj_brojeve(vector<long long>& a, long long& T) {
    int n;
    if(!(cin >> n >> T))
        return false;
    if(n < 0 || n > 100 || T < 0 || T > 1000000000)
        return false;

    a.resize(n);
    for(long long& x: a)
        if(!(cin >> x) || x < 1 || x > 1000000000)
            return false;
    return kraj_ulaza();
}

vector<int> priblizni_podskup(const vector<long long>& a, long long T) {
    int       n        = a.size();
    long long b        = 0;
    int       indeks_b = -1;

    for(int i = 0; i < n; i++) {
        // TODO 1: Zapamti a[i] i njegov indeks ako taj broj sam staje
        // u T i strogo je veci od b. Pri jednakosti ostavi prvi indeks.
        if(a[i] > b && a[i] <= T) {
            b        = a[i];
            indeks_b = i;
        }
    }

    vector<int> G;
    long long   A = 0;
    for(int i = 0; i < n; i++) {
        // TODO 2: Ako A + a[i] ne prelazi T, dodaj indeks i u G
        // i uvecaj A za a[i]. Preskakanje u G ne menja zapamceni b.
        // Za [2, 9] i T = 10 dobijamo A = 2, a b ostaje 9.
        if(A + a[i] <= T) {
            G.push_back(i);
            A += a[i];
        }
    }

    // TODO 3: Ako je b > A, vrati vektor sa samo indeksom indeks_b.
    // Inace vrati G. Biramo jedan podskup, ne sabiramo A i b.

    if(b > A) {
        return {indeks_b};
    }

    return G;
}

int main() {
    vector<long long> a;
    long long         T;
    if(!ucitaj_brojeve(a, T))
        return neispravan_ulaz();

    vector<int>  izbor = priblizni_podskup(a, T);
    vector<bool> vidjen(a.size(), false);
    long long    zbir = 0;
    int          n    = a.size();
    for(int i: izbor) {
        if(i < 0 || i >= n)
            return neispravan_rezultat();
        if(vidjen[i])
            return neispravan_rezultat();
        vidjen[i] = true;
        zbir += a[i];
    }

    cout << izbor.size() << '\n';
    for(int i: izbor)
        cout << i << ' ';
    cout << '\n' << zbir << '\n';
}
