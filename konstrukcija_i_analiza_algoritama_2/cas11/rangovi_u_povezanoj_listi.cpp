// Radionica: paralelni algoritmi, odeljci 8.2 i 8.3.
// C++17 simulacija: petlje se izvrsavaju SEKVENCIJALNO.
// Oznake paralelnih faza sluze razumevanju PRAM algoritma iz skripte.
#include <algorithm>
#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <vector>

// N[0] se ne koristi. Nil pokazivac ima vrednost 0.
// Glava je indeks prvog elementa; svaki element mora pripadati jednoj listi.
bool ispravnaLista(const std::vector<int>& N, int glava) {
    const int n = static_cast<int>(N.size()) - 1;
    if(glava < 1 || glava > n)
        return false;
    for(int i = 1; i <= n; ++i)
        if(N[i] < 0 || N[i] > n)
            return false;
    std::vector<bool> vidjen(static_cast<std::size_t>(n) + 1, false);
    int               broj = 0;
    for(int i = glava; i != 0; i = N[i]) {
        if(vidjen[i])
            return false;
        vidjen[i] = true;
        ++broj;
    }
    return broj == n;
}

std::vector<int> ucitajListu(int& glava) {
    int n;
    if(!(std::cin >> n >> glava) || n < 1 || n > 1024)
        throw std::runtime_error("Ocekuju se n i glava, 1 <= n <= 1024.");
    std::vector<int> N(static_cast<std::size_t>(n) + 1, 0);
    for(int i = 1; i <= n; ++i)
        if(!(std::cin >> N[i]))
            throw std::runtime_error("Nedostaje pokazivac.");
    if(!ispravnaLista(N, glava))
        throw std::runtime_error("Pokazivaci moraju opisivati jednu listu svih n elemenata.");
    return N;
}

std::vector<int> odrediRangove(const std::vector<int>& naredni) {
    // TODO: Simuliraj algoritam Rangovi sa udvostrucavanjem pokazivaca.
    // Kraj liste ima rang 1. Rezultat ima n+1 pozicija; indeks 0 se ne koristi.
    // Sacuvaj prethodno stanje za citanja u svakom paralelnom krugu.
    // Svaki aktivni procesor ima sopstveni pomeraj D[i].
    int n = naredni.size() - 1;

    std::vector<int> N = naredni;
    std::vector<int> R(n + 1, 0);
    std::vector<int> D(n + 1, 1);

    for(int i = 1; i <= n; i++) {
        if(N[i] == 0) {
            R[i] = 1;
        }
    }

    while(true) {
        const auto staroN = N;
        const auto staroR = R;

        bool imaAktivnih = false;
        for(int i = 1; i <= n; i++) {
            if(staroR[i] != 0) {
                continue;
            }

            imaAktivnih     = true;
            const int sused = staroN[i];
            if(staroR[sused] != 0) {
                R[i] = D[i] + staroR[sused];
            } else {
                N[i] = staroN[sused];
                D[i] *= 2;
            }
        }

        if(!imaAktivnih) {
            break;
        }
    }
    return R;
}

int main() {
    try {
        int        glava;
        const auto N = ucitajListu(glava);
        const auto R = odrediRangove(N);
        if(R.size() != N.size())
            throw std::runtime_error("Rezultat mora imati n+1 pozicija.");
        for(std::size_t i = 1; i < R.size(); ++i)
            std::cout << (i == 1 ? "" : " ") << R[i];
        std::cout << '\n';
    } catch(const std::exception& e) {
        std::cerr << "GRESKA: " << e.what() << '\n';
        return 1;
    }
}
