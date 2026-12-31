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
    int m = 1;
    // TODO 1. Dok je m < n, odredi broj novih kopija.
    while(m < n) {
        int broj_novi_kopija = n - m + 1;

        // TODO 2. Pozovi paralelno za kopiranja iz i u m + i.
        paralelno(broj_novi_kopija / 2, [&](int i) { a[m + i] = a[i]; });

        // TODO 3. Ažuriraj m tek po završetku čitave faze.
        m++;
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