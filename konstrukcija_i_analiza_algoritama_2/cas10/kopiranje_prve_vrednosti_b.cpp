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

void kopiraj(vector<int>& a) {
    int n = a.size();
    if(n == 1)
        return;
    int p = max(1, int(n / log2(n)));

    // TODO 1. Udvostručavaj broj kopija do p, kao u prvom delu.

    // TODO 2. Prođi kroz grupe koje počinju na p, 2p, 3p, ...

    // TODO 3. Za svaku grupu paralelno kopiraj iz prvih p polja.
    //         Poslednja grupa može biti kraća.

    int m = 1;
    while(m < p) {
        int broj_kopija = min(m, p - m);
        paralelno(broj_kopija, [&](int i) { a[m + i] = a[i]; });

        m += broj_kopija;
    }

    for(int k = p; k < n; k += p) {
        int broj = min(p, n - k);

        paralelno(broj, [&](int i) { a[k + i] = a[i]; });
    }
}

int main() {
    int n, x;
    if(!(cin >> n >> x) || n < 1 || n > 256) {
        cerr << "Unesi dužinu od 1 do 256 i ceo broj.\n";
        return 1;
    }
    vector<int> a(n);
    a[0] = x;
    kopiraj(a);
    for(int v: a)
        cout << v << ' ';
    cout << '\n';
}