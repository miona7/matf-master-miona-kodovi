#include <algorithm>
#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <vector>

struct Slog {
    int       id; // Jedinstven identifikator sloga.
    long long podatak;
    int       oznaka; // 0 ili 1.
};

void prefiksiPomocno(std::vector<long long>& x, std::size_t korak) {
    const std::size_t n = x.size() - 1;
    if(n <= 1)
        return;
    if(korak == n / 2) {
        x[n] = x[n / 2] + x[n];
        return;
    }
    // Nezavisne operacije prve paralelne faze.
    for(std::size_t i = 1; i <= n / (2 * korak); ++i)
        x[2 * i * korak] = x[(2 * i - 1) * korak] + x[2 * i * korak];

    prefiksiPomocno(x, 2 * korak);

    // Nezavisne operacije druge faze; izvrsavaju se posle rekurzije.
    for(std::size_t i = 1; i < n / (2 * korak); ++i)
        x[(2 * i + 1) * korak] = x[2 * i * korak] + x[(2 * i + 1) * korak];
}

// Dati pomocni algoritam: prefiksne sume proizvoljne duzine.
std::vector<std::size_t> prefiksneSume(const std::vector<int>& a) {
    if(a.empty())
        return {};
    std::size_t n = 1;
    while(n < a.size())
        n *= 2;
    std::vector<long long> rad(n + 1, 0);
    for(std::size_t i = 0; i < a.size(); ++i)
        rad[i + 1] = a[i];
    prefiksiPomocno(rad, 1);
    std::vector<std::size_t> s(a.size());
    for(std::size_t i = 0; i < a.size(); ++i)
        s[i] = static_cast<std::size_t>(rad[i + 1]);
    return s;
}

std::vector<Slog> prepakuj(const std::vector<Slog>& ulaz) {
    // TODO: Slogove sa oznakom 1 stavi ispred slogova sa oznakom 0.
    // Sacuvaj sve podatke i relativni redosled unutar obe grupe.
    // Koristi datu funkciju prefiksneSume i poseban izlazni vektor.

    if(ulaz.empty()) {
        return {};
    }

    int n = ulaz.size();

    std::vector<int> oznake(n);
    std::vector<int> komplement(n);

    for(int i = 0; i < ulaz.size(); i++) {
        oznake[i]     = ulaz[i].oznaka;
        komplement[i] = 1 - ulaz[i].oznaka;
    }

    const auto S = prefiksneSume(oznake);
    const auto Z = prefiksneSume(komplement);

    const std::size_t M = S.back(); // ukupan broj jedinica

    std::vector<Slog> izlaz(n);
    // U pravom EREW izvrsavanju prethodno raspodeliti zasebne kopije M.
    // Ovde je petlja sekvencijalna, pa nema konkurentnog citanja M.
    for(std::size_t i = 0; i < n; ++i) {
        const std::size_t pozicija = ulaz[i].oznaka ? S[i] : M + Z[i];
        izlaz[pozicija - 1]        = ulaz[i];
    }

    return izlaz;
}

int main() {
    try {
        int n;
        if(!(std::cin >> n) || n < 0 || n > 1024)
            throw std::runtime_error("Ocekuje se 0 <= n <= 1024.");
        std::vector<Slog> ulaz(static_cast<std::size_t>(n));
        std::vector<int>  ids;
        for(auto& s: ulaz) {
            if(!(std::cin >> s.id >> s.podatak >> s.oznaka) || s.id < 1 || s.id > 1000000 ||
               s.podatak < -1000000 || s.podatak > 1000000 || (s.oznaka != 0 && s.oznaka != 1))
                throw std::runtime_error("Neispravan slog.");
            if(std::find(ids.begin(), ids.end(), s.id) != ids.end())
                throw std::runtime_error("Identifikatori moraju biti jedinstveni.");
            ids.push_back(s.id);
        }
        auto izlaz = prepakuj(ulaz);
        std::cout << izlaz.size() << '\n';
        for(const auto& s: izlaz)
            std::cout << s.id << ' ' << s.podatak << ' ' << s.oznaka << '\n';
    } catch(const std::exception& e) {
        std::cerr << "GRESKA: " << e.what() << '\n';
        return 1;
    }
}