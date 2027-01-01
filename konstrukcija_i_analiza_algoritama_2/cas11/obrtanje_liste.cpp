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

struct RezultatObrtanja {
    std::vector<int> naredni; // Novi pokazivaci N[1..n], uz neiskorisceni indeks 0.
    int              glava;   // Indeks prvog elementa obrnute liste.
};

RezultatObrtanja obrniListu(const std::vector<int>& N) {
    // TODO: Vrati nove pokazivace i novu glavu, bez premestanja elemenata.
    // Koristi poseban vektor pokazivaca; 0 oznacava kraj.
    // Razmisli koji element postaje prethodnik elementa N[i].
    RezultatObrtanja rez{std::vector<int>(N.size(), 0), 0};

    for(int i = 1; i < N.size(); i++) {
        if(N[i] == 0) {
            rez.glava = i;
        } else {
            rez.naredni[N[i]] = i;
        }
    }

    return rez;
}

int main() {
    try {
        int        glava;
        const auto N        = ucitajListu(glava);
        const auto rezultat = obrniListu(N);
        if(rezultat.naredni.size() != N.size())
            throw std::runtime_error("Novi vektor mora imati n+1 pozicija.");
        std::cout << rezultat.glava << '\n';
        for(std::size_t i = 1; i < N.size(); ++i)
            std::cout << (i == 1 ? "" : " ") << rezultat.naredni[i];
        std::cout << '\n';
    } catch(const std::exception& e) {
        std::cerr << "GRESKA: " << e.what() << '\n';
        return 1;
    }
}
