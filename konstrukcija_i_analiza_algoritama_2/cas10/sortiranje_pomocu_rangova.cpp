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

vector<int> sortiraj(const vector<int>& x) {
    int                 n = x.size();
    vector<vector<int>> a(n, vector<int>(n));

    paralelno(n * n, [&](int k) {
        int i = k / n, j = k % n;
        // TODO 1. Popuni a[i][j] poređenjem x[j] i x[i].
        a[i][j] = (x[j] < x[i]);
    });

    // TODO 2. Dok je širina veća od 1, paralelno saberi
    //         susedna polja svake vrste u novu matricu.
    //         Zadrži poslednje polje ako nema par.
    int sirina = n;
    while(sirina > 1) {
        int nova = (sirina + 1) / 2;

        vector<vector<int>> zbir(n, vector<int>(nova));

        paralelno(n * nova, [&](int k) {
            int i = k / nova;
            int j = k % nova;
            int s = a[i][2 * j];
            if(2 * j + 1 < sirina) {
                s += a[i][2 * j + 1];
            }

            zbir[i][j] = s;
        });

        a.swap(zbir);
        sirina = nova;
    }

    vector<int> izlaz(n);
    // TODO 3. Kada su zbirovi gotovi, paralelno rasporedi x[i].
    paralelno(n, [&](int i) {
        int indeks    = a[i][0]; // broj strogo manjih
        izlaz[indeks] = x[i];
    });

    return izlaz;
}

int main() {
    int n;
    if(!(cin >> n) || n < 1 || n > 128) {
        cerr << "Dužina mora biti od 1 do 128.\n";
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
    vector<int> y = sortiraj(x);
    for(int v: y)
        cout << v << ' ';
    cout << '\n';
}