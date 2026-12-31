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

int disjunkcija(const vector<int>& x) {
    atomic<int> z{0};
    int         n = x.size();
    paralelno(n * n, [&](int posao) {
        int i = posao / n;
        int j = posao % n;
        // TODO 1. Za i < j proveri bitove i po potrebi pozovi z.store(1).
        if(i < j) {
            if(x[i] == 1 || x[j] == 1) {
                z.store(1);
            }
        }
    });
    // TODO 2. Ako je z.load() i dalje 0, razmotri x[0].
    if(z.load() == 0) {
        return x[0];
    }

    return z.load();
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
    for(int v: x) {
        if(v != 0 && v != 1) {
            cerr << "Dozvoljeni su samo bitovi 0 i 1.\n";
            return 1;
        }
    }
    cout << disjunkcija(x) << '\n';
}