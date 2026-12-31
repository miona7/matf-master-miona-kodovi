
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

// Isti postupak sa dve varijante prenosa kao u 8.1.
// Jedna nit obrađuje ceo par. Različiti parovi rade istovremeno.
string saberi(string a, string b) {
    int n = max(a.size(), b.size());
    a     = string(n - a.size(), '0') + a;
    b     = string(n - b.size(), '0') + b;
    vector<Blok> nivo(n);
    for(int i = 0; i < n; ++i)
        nivo[i] = jedanBit(a[n - 1 - i], b[n - 1 - i]);
    while(n > 1) {
        vector<Blok> nov((n + 1) / 2);
        for(int i = 0; i < n / 2; ++i) {
            for(int c = 0; c <= 1; ++c) {
                Ishod d      = nivo[2 * i].za[c];
                Ishod g      = nivo[2 * i + 1].za[d.prenos];
                nov[i].za[c] = {g.bitovi + d.bitovi, g.prenos};
            }
        }
        if(n % 2 == 1)
            nov.back() = nivo.back();
        nivo.swap(nov);
        n = nivo.size();
    }
    Ishod zbir = nivo[0].za[0];
    if(zbir.prenos == 1)
        return "1" + zbir.bitovi;
    return bezNula(zbir.bitovi);
}

string saberiSve(vector<string> x) {
    // TODO 1. Dok ima više od jednog broja, napravi vektor za novo kolo.
    while(x.size() > 1) {
        int            k = x.size();
        vector<string> nov((k + 1) / 2);

        // TODO 2. Pozovi paralelno(k / 2, ...) i u posao i smesti
        //         saberi(x[2*i], x[2*i + 1]).
        paralelno(k / 2, [&](int i) { nov[i] = saberi(x[2 * i], x[2 * i + 1]); });

        // TODO 3. Prenesi broj bez para, pa zameni vektore.
        if(k % 2 == 1) {
            nov.back() = x.back();
        }

        x.swap(nov);
    }
    // TODO 4. Vrati poslednji broj bez vodećih nula.
    return bezNula(x[0]);
}

int main() {
    int k;
    if(!(cin >> k) || k < 1 || k > 64) {
        cerr << "Broj sabiraka treba da bude od 1 do 64.\n";
        return 1;
    }
    vector<string> x(k);
    for(string& broj: x) {
        if(!(cin >> broj) || !ispravan(broj)) {
            cerr << "Svaki sabirak treba da ima od 1 do 128 bitova.\n";
            return 1;
        }
    }
    cout << saberiSve(x) << '\n';
}