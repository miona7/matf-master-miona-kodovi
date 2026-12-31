// Tri broja sa zadatim verovatnoćama
// Data su tri različita cela broja x, y i z i njihovi nenegativni celobrojni procenti px, py i pz,
// čiji je zbir 100. Funkcija rand(a, b) uniformno bira ceo broj iz zatvorenog intervala [a, b].
// Napiši funkciju koja pomoću nje vraća x, y ili z sa odgovarajućim zadatim verovatnoćama.
// Obrazloži i slučaj kada je neki procenat nula. Primer: P(x) = 40%, P(y) = 25%, P(z) = 35%.

#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <limits>
#include <random>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace pokus {
    struct Sledeci {
        int  a, b;
        bool pristrasan;
    };
    struct Ponestalo {};

    std::mt19937        gen;
    std::vector<int>    traka, koraci;
    std::vector<int>    ishodi;
    std::vector<double> ciljevi;

    int px = 40, py = 25, pz = 35, n = 6, procenat = 25, x = 1, y = 2, z = 3;
    int mesto = 0, pozivi = 0, rezim = 0; // 0: uzorak, 1: traka, 2: stablo

    int uzmi(int a, int b, bool pristrasan = false) {
        if(a > b) {
            throw std::runtime_error("Neispravan opseg izvora.");
        }

        if(++pozivi > 100000) {
            throw std::runtime_error("Preko 100000 poziva za jedan izlaz.");
        }

        int v = 0;
        if(rezim == 0) {
            if(pristrasan) {
                v = std::uniform_int_distribution<int>(1, 100)(gen) <= procenat;
            } else {
                v = std::uniform_int_distribution<int>(a, b)(gen);
            }
        } else if(mesto == static_cast<int>(traka.size())) {
            if(rezim == 2) {
                throw Sledeci{a, b, pristrasan};
            }
            throw Ponestalo{};
        } else {
            v = traka[mesto++];
            if(v < a || v > b) {
                throw std::runtime_error("Broj na traci je izvan opsega pozvanog izvora.");
            }
        }

        if(rezim == 1) {
            koraci.push_back(v);
        }
        return v;
    }
} // namespace pokus

int rand(int a, int b) {
    return pokus::uzmi(a, b);
}

#line 1 "resenje.cpp"
int izaberi(int x, int y, int z, int px, int py, int pz) {
    // Podeli skup jednakoverovatnih ishoda prema zadatim procentima.
    // Obrati pažnju na granice i procente jednake nuli.
    int r = rand(1, 100);

    if(r <= px) {
        return x;
    }

    if(r <= px + py) {
        return y;
    }

    return z;
}

#line 1 "provera.cpp"
namespace pokus {
    int resi() {
        return izaberi(x, y, z, px, py, pz);
    }

    void pripremi() {
        ishodi  = {x, y, z};
        ciljevi = {px / 100.0, py / 100.0, pz / 100.0};
    }
} // namespace pokus

namespace pokus {
    int indeks(int vrednost) {
        auto it = std::find(ishodi.begin(), ishodi.end(), vrednost);

        if(it == ishodi.end()) {
            throw std::runtime_error("Povratna vrednost je van trazenog skupa.");
        }
        return static_cast<int>(it - ishodi.begin());
    }

    template <class T> void niz(const std::vector<T>& v) {
        std::cout << '[';
        for(std::size_t i = 0; i < v.size(); ++i) {
            if(i) {
                std::cout << ',';
            }
            std::cout << v[i];
        }

        std::cout << ']';
    }

    std::vector<double> mase;
    double              otvoreno = 0, greskaPoziva = 0;
    int                 cvorovi = 0, listovi = 0, najdublji = 0;

    void istrazi(double masa, int dubina, int budzet) {
        if(cvorovi >= 20000) {
            otvoreno += masa;
            return;
        }

        ++cvorovi;
        mesto = pozivi = 0;
        try {
            int i = indeks(resi());
            mase[i] += masa;
            greskaPoziva += masa * pozivi;
            ++listovi;
            najdublji = std::max(najdublji, pozivi);
        } catch(const Sledeci& s) {
            long long sirina = static_cast<long long>(s.b) - s.a + 1;

            if(dubina >= budzet || sirina > 300) {
                otvoreno += masa;
                return;
            }

            for(long long i = s.a; i <= s.b; ++i) {
                double ver =
                    s.pristrasan ? (i == 1 ? procenat : 100 - procenat) / 100.0 : 1.0 / sirina;
                if(!ver) {
                    continue;
                }
                traka.push_back(static_cast<int>(i));
                istrazi(masa * ver, dubina + 1, budzet);
                traka.pop_back();
            }
        }
    }
} // namespace pokus

// Bez argumenata program pokrece 10000 generisanja i ispisuje frekvencije.
// Argumenti: rezim (sample/tape/audit), seme, broj izlaza, px, py, pz, n,
// verovatnoca jedinice u procentima, x, y, z, dubina stabla, pa vrednosti trake.
int main(int argc, char** argv) {
    using namespace pokus;
    try {
        auto broj = [&](int i, int rezerva) { return argc > i ? std::stoi(argv[i]) : rezerva; };

        std::string mod = argc > 1 ? argv[1] : "sample";

        gen.seed(static_cast<unsigned>(broj(2, 42)));

        int k = broj(3, 10000);

        px       = broj(4, 40);
        py       = broj(5, 25);
        pz       = broj(6, 35);
        n        = broj(7, 6);
        procenat = broj(8, 25);

        x = broj(9, 1);
        y = broj(10, 2);
        z = broj(11, 3);

        if(k < 1 || k > 100000 || n < 1 || n > 30 || procenat < 1 || procenat > 99 || px < 0 ||
           py < 0 || pz < 0 || static_cast<long long>(px) + py + pz != 100 || x == y || x == z ||
           y == z) {
            throw std::runtime_error("Neispravni parametri.");
        }

        pripremi();
        std::cout.precision(15);

        if(mod == "sample") {
            std::vector<int> frekv(ishodi.size(), 0), prvi;
            long long        ukupno = 0;
            for(int i = 0; i < k; ++i) {
                pozivi = 0;
                int v  = resi();

                ++frekv[indeks(v)];
                ukupno += pozivi;

                if(i < 20) {
                    prvi.push_back(v);
                }
            }
            std::cout << "{\"counts\":";
            niz(frekv);

            std::cout << ",\"calls\":" << ukupno << ",\"first\":";
            niz(prvi);
        } else if(mod == "tape") {
            rezim = 1;
            for(int i = 13; i < argc; i++) {
                traka.push_back(std::stoi(argv[i]));
            }

            try {
                int v = resi();
                indeks(v);
                std::cout << "{\"value\":" << v << ",\"incomplete\":false";
            } catch(const Ponestalo&) {
                std::cout << "{\"incomplete\":true";
            }
            std::cout << ",\"trace\":";
            niz(koraci);
        } else if(mod == "audit") {
            rezim = 2;
            int d = broj(12, 6);
            if(d < 0 || d > 10) {
                throw std::runtime_error("Neispravna dubina stabla.");
            }

            mase.assign(ishodi.size(), 0);
            istrazi(1.0, 0, d);
            std::cout << "{\"mass\":";
            niz(mase);
            std::cout << ",\"open\":" << otvoreno << ",\"nodes\":" << cvorovi
                      << ",\"leaves\":" << listovi << ",\"callsBound\":" << greskaPoziva;
        } else {
            throw std::runtime_error("Nepoznat rezim.");
        }

        std::cout << ",\"labels\":";
        niz(ishodi);
        std::cout << ",\"target\":";
        niz(ciljevi);
        std::cout << "}\n";
        return 0;
    } catch(const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}