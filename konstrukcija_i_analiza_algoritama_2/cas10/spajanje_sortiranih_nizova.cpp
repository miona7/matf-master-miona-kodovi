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

vector<int> objedini(const vector<int>& a, const vector<int>& b) {
    int         n = a.size(), m = b.size();
    vector<int> izlaz(n + m);

    // Svaki a[i] proverava m + 1 mogućih razmaka u b.
    // Svaki b[j] proverava n + 1 mogućih razmaka u a.
    int posloviA = n * (m + 1);
    int posloviB = m * (n + 1);
    paralelno(posloviA + posloviB, [&](int posao) {
        if(posao < posloviA) {
            int i = posao / (m + 1);
            int k = posao % (m + 1);
            // TODO 1. Da li je tačno k elemenata b strogo manje od a[i]?
            // Proveri oba kraja razmaka. Pazi na k = 0 i k = m.
            // Ako jeste, upiši a[i] u izlaz[i + k].
            bool levo  = k == 0 || b[k - 1] < a[i];
            bool desno = k == m || a[i] <= b[k];

            if(levo && desno) {
                izlaz[i + k] = a[i];
            }
        } else {
            int redni = posao - posloviA;
            int j     = redni / (n + 1);
            int k     = redni % (n + 1);
            // TODO 2. Da li je tačno k elemenata a manje ili jednako b[j]?
            // Ako jeste, upiši b[j] u izlaz[j + k].

            bool levo  = k == 0 || a[k - 1] <= b[j];
            bool desno = k == n || b[j] < a[k];

            if(levo && desno) {
                izlaz[j + k] = b[j];
            }
        }
    });

    return izlaz;
}

int main() {
    int n, m;
    if(!(cin >> n >> m) || n < 0 || m < 0 || n > 128 || m > 128) {
        cerr << "Obe dužine moraju biti od 0 do 128.\n";
        return 1;
    }
    vector<int> a(n), b(m);
    for(int& v: a)
        cin >> v;
    for(int& v: b)
        cin >> v;
    if(!cin || !is_sorted(a.begin(), a.end()) || !is_sorted(b.begin(), b.end())) {
        cerr << "Proveri broj elemenata i neopadajući poredak oba niza.\n";
        return 1;
    }
    vector<int> y = objedini(a, b);
    for(int v: y)
        cout << v << ' ';
    cout << '\n';
}