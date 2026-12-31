#include <iostream>
#include <vector>
#include <algorithm>
#include <utility>
#include <string>
#include <cstdlib>
using namespace std;

// Ucitavanje i ispis su pripremljeni. Dopuni funkciju iz zadatka.
int neispravan_ulaz() {
    cout << "NEISPRAVAN_ULAZ\n";
    return 0;
}

int neispravan_rezultat() {
    cout << "NEISPRAVAN_REZULTAT\n";
    return 0;
}

bool kraj_ulaza() {
    string visak;
    if(cin >> visak)
        return false;
    return true;
}

bool ucitaj_graf(int& n, vector<pair<int, int>>& grane) {
    int m;
    if(!(cin >> n >> m))
        return false;
    if(n < 0 || n > 60 || m < 0 || m > 300)
        return false;

    // Obe orijentacije predstavljaju istu neusmerenu granu.
    vector<vector<bool>> postoji(n, vector<bool>(n, false));
    grane.clear();
    for(int i = 0; i < m; i++) {
        int u, v;
        if(!(cin >> u >> v))
            return false;
        if(u < 0 || u >= n || v < 0 || v >= n)
            return false;
        if(u == v || postoji[u][v])
            return false;

        postoji[u][v] = postoji[v][u] = true;
        grane.push_back({u, v});
    }
    return true;
}

vector<int> pohlepna_klika(int n, const vector<pair<int, int>>& grane) {
    vector<vector<bool>> susedan(n, vector<bool>(n, false));
    vector<int>          stepen(n, 0);
    // TODO 1: Za svaku granu u-v oznaci susednost u oba smera
    // i uvecaj stepene oba cvora. Krajevi su grana.first i grana.second.
    for(const auto& [u, v]: grane) {
        susedan[u][v] = true;
        susedan[v][u] = true;

        stepen[u]++;
        stepen[v]++;
    }

    vector<int> redosled;
    // TODO 2: Za svaki stepen k od n-1 do 0 upisi u redosled
    // sve cvorove stepena k, od najmanjeg ka najvecem indeksu.
    for(int k = n - 1; k >= 0; k--) {
        for(int u = 0; u < n; u++) {
            if(stepen[u] == k) {
                redosled.push_back(u);
            }
        }
    }

    vector<int> klika;
    // TODO 3: Za svaki v iz redosleda proveri da li je susedan
    // svakom clanu klike. Ako jeste, dodaj ga u kliku.
    for(int v: redosled) {
        bool susedan_sa_svima = true;
        for(int u: klika) {
            if(!susedan[v][u]) {
                susedan_sa_svima = false;
                break;
            }
        }

        if(susedan_sa_svima) {
            klika.push_back(v);
        }
    }

    sort(klika.begin(), klika.end());
    return klika;
}

int main() {
    int                    n;
    vector<pair<int, int>> grane;
    if(!ucitaj_graf(n, grane) || !kraj_ulaza())
        return neispravan_ulaz();

    vector<int> klika = pohlepna_klika(n, grane);
    cout << klika.size() << '\n';
    for(int v: klika)
        cout << v << ' ';
    cout << '\n';
}
