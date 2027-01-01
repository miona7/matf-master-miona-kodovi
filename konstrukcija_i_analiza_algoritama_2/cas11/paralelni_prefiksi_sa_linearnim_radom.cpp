// Radionica: paralelni algoritmi, odeljci 8.2 i 8.3.
// C++17 simulacija: petlje se izvrsavaju SEKVENCIJALNO.
// Oznake paralelnih faza sluze razumevanju PRAM algoritma iz skripte.
#include <algorithm>
#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <vector>

void paralelniPrefiksi(std::vector<long long>& x, std::size_t korak) {
    // TODO: Izracunaj prefikse algoritmom PP_2 iz zadatka 8.12.
    // x[0] je neiskoriscen; elementi su x[1], ..., x[n].
    // korak je razmak aktivnih pozicija; prvi poziv koristi korak = 1.
    // Sacuvaj redosled faza i obradi trivijalan slucaj.

    // baza rekurzije
    int n = x.size() - 1;
    if(n <= 1) {
        return;
    }

    if(korak == n / 2) {
        x[n] += x[korak];
        return;
    }

    // spajanje parnih
    for(int i = 1; i <= n / (2 * korak); i++) {
        x[2 * i * korak] += x[(2 * i - 1) * korak];
    }

    // rekurzija
    paralelniPrefiksi(x, korak * 2);

    // spajanje neparnih
    for(int i = 1; i <= n / (2 * korak) - 1; i++) {
        x[(2 * i + 1) * korak] += x[2 * i * korak];
    }
}

int main() {
    try {
        int n;
        if(!(std::cin >> n) || n < 1 || n > 1024 || (n & (n - 1)))
            throw std::runtime_error("n mora biti stepen dvojke, 1 <= n <= 1024.");
        std::vector<long long> x(static_cast<std::size_t>(n) + 1);
        for(int i = 1; i <= n; ++i)
            if(!(std::cin >> x[i]) || x[i] < -1000000 || x[i] > 1000000)
                throw std::runtime_error("Neispravan element niza.");
        paralelniPrefiksi(x, 1);
        for(int i = 1; i <= n; ++i)
            std::cout << (i == 1 ? "" : " ") << x[i];
        std::cout << '\n';
    } catch(const std::exception& e) {
        std::cerr << "GRESKA: " << e.what() << '\n';
        return 1;
    }
}
