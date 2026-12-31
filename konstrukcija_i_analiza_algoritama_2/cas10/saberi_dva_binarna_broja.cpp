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

bool ispravan(const string& a) {
    return !a.empty() && a.size() <= 128 && a.find_first_not_of("01") == string::npos;
}

string bezNula(const string& a) {
    size_t prva = a.find('1');
    if(prva == string::npos)
        return "0";
    return a.substr(prva);
}

struct Ishod {
    string bitovi;
    int    prenos = 0; // izlazni prenos bloka
};

struct Blok {
    Ishod za[2]; // za[c] opisuje zbir sa ulaznim prenosom c
};

Blok jedanBit(char a, char b) {
    Blok blok;
    for(int c = 0; c <= 1; ++c) {
        int zbir          = (a - '0') + (b - '0') + c;
        blok.za[c].bitovi = to_string(zbir % 2);
        blok.za[c].prenos = zbir / 2;
    }
    return blok;
}

string saberi(string a, string b) {
    int n = max(a.size(), b.size());
    a     = string(n - a.size(), '0') + a;
    b     = string(n - b.size(), '0') + b;
    vector<Blok> nivo(n);
    // TODO 1. Pozovi jedanBit za svaki par bitova. Kreni zdesna.
    paralelno(n, [&](int i) {
        // nivo[i] = ...
        nivo[i] = jedanBit(a[n - i - 1], b[n - i - 1]);
    });

    while(n > 1) {
        vector<Blok> nov((n + 1) / 2);
        paralelno(n / 2, [&](int i) {
            // TODO 2. Za c = 0 i c = 1 pogledaj nivo[2*i].za[c].
            // Izlazni prenos bira ishod iz nivo[2*i + 1].
            // U nov[i].za[c] upiši bitove višeg pa nižeg dela
            // i izlazni prenos višeg dela.
            const Blok& nizi = nivo[2 * i];
            const Blok& visi = nivo[2 * i + 1];

            for(int c = 0; c <= 1; c++) {
                Ishod d = nizi.za[c];
                Ishod g = visi.za[d.prenos];

                nov[i].za[c] = {g.bitovi + d.bitovi, g.prenos};
            }
        });
        // TODO 3. Prenesi poslednji blok ako nema par.
        if(n % 2 == 1) {
            nov.back() = nivo.back();
        }

        nivo.swap(nov);
        n = nivo.size();
    }
    // TODO 4. Uzmi za[0], dodaj eventualni prenos i ukloni vodeće nule.
    Ishod zbir = nivo[0].za[0];
    if(zbir.prenos == 1) {
        return "1" + zbir.bitovi;
    }

    return bezNula(zbir.bitovi);
}

int main() {
    string a, b;
    if(!(cin >> a >> b) || !ispravan(a) || !ispravan(b)) {
        cerr << "Unesi dva binarna broja do 128 bitova.\n";
        return 1;
    }
    cout << saberi(a, b) << '\n';
}