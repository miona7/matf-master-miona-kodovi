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

bool proveri_bojenje(const std::vector<std::vector<int>>& g, const std::vector<int>& boja) {
    if(boja.size() != g.size()) {
        return false;
    }

    // TODO 1. Proveri da je svaka boja u skupu {0,1,2}.
    for(int i = 0; i < boja.size(); i++) {
        if(boja[i] != 0 && boja[i] != 1 && boja[i] != 2) {
            return false;
        }
    }

    // TODO 2. Prođi kroz parove u<v. Ako g[u][v]==1, boje moraju biti različite.
    for(int u = 0; u < g.size(); u++) {
        for(int v = u + 1; v < g.size(); v++) {
            if(g[u][v] == 1 && boja[u] == boja[v]) {
                return false;
            }
        }
    }

    // TODO 3. Vrati true tek kada svi čvorovi i sve grane prođu proveru.
    // Dve boje su dozvoljene; uslov je NAJVIŠE tri, ne tačno tri korišćene.
    return true;
}

int main() {
    std::vector<std::vector<int>> g;

    if(!ucitaj_graf(g)) {
        return neispravan_ulaz();
    }
    
    std::vector<int> boja(g.size());

    for(int i = 0; i < (int)boja.size(); i++) {
        if(!(std::cin >> boja[i])) {
            return neispravan_ulaz();
        }
    }
    
    if(!kraj_ulaza()) {
        return neispravan_ulaz();
    }

    std::cout << (proveri_bojenje(g, boja) ? "DA" : "NE") << '\n';
}
