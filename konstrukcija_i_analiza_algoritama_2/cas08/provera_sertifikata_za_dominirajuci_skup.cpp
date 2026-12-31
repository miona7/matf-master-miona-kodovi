#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
#include <cstdlib>

// Osnova programa je pripremljena za radionicu prema skripti 09.
// Učitavanje, provere granica ulaza i ispis već su napisani.
int neispravan_ulaz() {
    std::cout << "NEISPRAVAN_ULAZ\n";
    return 0;
}
bool kraj_ulaza() {
    std::string visak;
    return !(std::cin >> visak);
}

// Prost neusmeren graf; ponovljena grana se pamti samo jednom.
bool ucitaj_graf(std::vector<std::vector<int>>& g, int najveci_n = 60) {
    int n, m;
    if(!(std::cin >> n >> m) || n < 0 || n > najveci_n || m < 0 || m > 3600) {
        return false;
    }

    g.assign(n, std::vector<int>(n, 0));

    for(int e = 0; e < m; e++) {
        int u, v;
        if(!(std::cin >> u >> v) || u < 0 || v < 0 || u >= n || v >= n || u == v) {
            return false;
        }

        g[u][v] = g[v][u] = 1;
    }
    return true;
}

bool ucitaj_skup(std::vector<int>& skup) {
    int r;
    if(!(std::cin >> r) || r < 0 || r > 120) {
        return false;
    }

    skup.resize(r);
    for(int i = 0; i < r; i++) {
        if(!(std::cin >> skup[i])) {
            return false;
        }
    }

    return true;
}

bool proveri_dominirajuci(const std::vector<std::vector<int>>& g, const std::vector<int>& skup,
                          int k) {
    int              n = (int)g.size();
    std::vector<int> izabran(n, 0);
    // TODO 1. Proveri odgovarajuću granicu veličine skupa prema k.
    if(skup.size() < k) {
        return false;
    }

    // TODO 2. Proveri svaku oznaku pre indeksiranja vektora.
    //         Odbaci ponovljenu oznaku: sertifikat treba da opisuje skup.
    //         Zabeleži izabrane čvorove u izabran.
    for(int i = 0; i < skup.size(); i++) {
        if(skup[i] < 0 || skup[i] >= n || izabran[skup[i]] == 1) {
            return false;
        }

        izabran[skup[i]] = 1;
    }

    // TODO 3. Svaki čvor mora biti izabran ili imati izabranog suseda.
    for(int u = 0; u < n; u++) {
        bool pokriven = (izabran[u] == 1);

        for(int v = 0; v < n; v++) {
            if(g[u][v] == 1 && izabran[v] == 1) {
                pokriven = true;
            }
        }

        if(!pokriven) {
            return false;
        }
    }

    return true;
}

int main() {
    std::vector<std::vector<int>> g;
    int                           k;
    std::vector<int>              skup;

    if(!ucitaj_graf(g) || !(std::cin >> k) || k < 0 || k > 100 || !ucitaj_skup(skup) ||
       !kraj_ulaza()) {
        return neispravan_ulaz();
    }

    std::cout << (proveri_dominirajuci(g, skup, k) ? "DA" : "NE") << '\n';
}
