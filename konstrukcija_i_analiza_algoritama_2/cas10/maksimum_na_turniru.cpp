
#include <algorithm>
#include <atomic>
#include <cmath>
#include <iostream>
#include <set>
#include <string>
#include <thread>
#include <vector>
using namespace std;

// Jedan poziv predstavlja jednu fazu. Poslovi su numerisani od 0.
// Na primer, za četiri niti, nit 1 obrađuje poslove 1, 5, 9, ...
template <class Posao> void paralelno(int broj, Posao posao) {
    int            p = min(4, broj);
    vector<thread> niti;
    for(int t = 0; t < p; ++t) {
        // t se kopira. Svaka nit pamti svoj redni broj.
        niti.emplace_back([&, t]() {
            for(int i = t; i < broj; i += p)
                posao(i);
        });
    }
    // Tek kada se sve niti završe, koristimo rezultate ove faze.
    for(thread& nit: niti)
        nit.join();
}

struct Kandidat {
    int vrednost;
    int pozicija; // originalna pozicija, počev od 1
};

Kandidat bolji(Kandidat a, Kandidat b) {
    if(a.vrednost > b.vrednost)
        return a;
    if(a.vrednost < b.vrednost)
        return b;
    if(a.pozicija > b.pozicija)
        return a;
    return b;
}

Kandidat turnir(vector<Kandidat> a) {
    // TODO 1. Dok ima više kandidata, napravi niz za sledeće kolo.
    while(a.size() > 1) {
        int              k = a.size();
        vector<Kandidat> nov((k + 1) / 2);

        // TODO 2. Paralelno uporedi parove pozivom bolji(a[...], a[...]).
        paralelno(k / 2, [&](int i) { nov[i] = bolji(a[2 * i], a[2 * i + 1]); });

        // TODO 3. Prenesi kandidata bez para i zameni vektore.

        if(k % 2 == 1) {
            nov.back() = a.back();
        }

        a.swap(nov);
    }

    return a[0];
}

int main() {
    int n;
    if(!(cin >> n) || n < 1 || n > 256) {
        cerr << "Dužina mora biti od 1 do 256.\n";
        return 1;
    }
    vector<int> x(n);
    for(int& v: x) {
        if(!(cin >> v)) {
            cerr << "Unesi n celih brojeva.\n";
            return 1;
        }
    }
    vector<Kandidat> a(n);
    for(int i = 0; i < n; ++i)
        a[i] = {x[i], i + 1};
    Kandidat res = turnir(a);
    cout << res.vrednost << ' ' << res.pozicija << '\n';
}