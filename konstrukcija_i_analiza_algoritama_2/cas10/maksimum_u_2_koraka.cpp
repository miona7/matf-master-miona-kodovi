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

int indeksMaksimuma(const vector<int>& x) {
    int                 n = x.size();
    vector<atomic<int>> ostao(n);
    for(auto& v: ostao)
        v.store(1);

    // Paralelno obrađujemo gornji trougao matrice parova.
    paralelno(n * n, [&](int posao) {
        int i = posao / n;
        int j = posao % n;
        if(i >= j)
            return;
        // TODO 1. Odredi ko gubi i samo njemu upiši 0 sa store().
        // Brojevi su različiti, pa poređenje ima jednog pobednika.
        if(x[j] < x[i]) {
            ostao[j].store(0);
        } else {
            ostao[i].store(0);
        }
    });

    atomic<int> indeks{-1};
    paralelno(n, [&](int i) {
        // TODO 2. Ako je ostao[i].load() jednako 1, objavi indeks i.
        if(ostao[i].load() == 1) {
            indeks.store(i);
        }
    });
    return indeks.load();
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
    if(set<int>(x.begin(), x.end()).size() != x.size()) {
        cerr << "Ovaj zadatak zahteva različite brojeve.\n";
        return 1;
    }
    int i = indeksMaksimuma(x);
    if(i < 0 || i >= n) {
        cerr << "Nije pronađen ispravan indeks pobednika.\n";
        return 1;
    }
    cout << x[i] << ' ' << i + 1 << '\n';
}