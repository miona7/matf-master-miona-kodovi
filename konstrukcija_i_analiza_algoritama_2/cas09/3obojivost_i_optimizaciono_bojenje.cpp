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

vector<int> prvo_slobodno_bojenje(int n, const vector<pair<int, int>>& grane,
                                  const vector<int>& redosled) {
    vector<vector<int>> susedi(n);
    // TODO 1: Za svaku granu u-v upisi oba smera susedstva.
    // Krajevi grane su grana.first i grana.second.

    for(const auto& [u, v]: grane) {
        susedi[u].push_back(v);
        susedi[v].push_back(u);
    }

    vector<int> boja(n, -1); // -1 znaci da cvor jos nema boju.
    for(int v: redosled) {
        vector<bool> zauzeta(n, false);
        // TODO 2: Prodji kroz susede cvora v. Ako sused u ima boju,
        // oznaci tu boju kao zauzetu. Preskoci susede sa bojom -1.
        for(int u: susedi[v]) {
            if(boja[u] != -1) {
                zauzeta[boja[u]] = true;
            }
        }

        // TODO 3: Kreni od 0 i pronadji prvu slobodnu boju.
        // Upisi je u boja[v].
        for(int i = 0; i < n; i++) {
            if(!zauzeta[i]) {
                boja[v] = i;
                break;
            }
        }
    }
    return boja;
}

int main() {
    int                    n;
    vector<pair<int, int>> grane;
    if(!ucitaj_graf(n, grane))
        return neispravan_ulaz();

    vector<int>  redosled(n);
    vector<bool> vidjen(n, false);
    for(int& v: redosled) {
        if(!(cin >> v))
            return neispravan_ulaz();
        if(v < 0 || v >= n || vidjen[v])
            return neispravan_ulaz();
        vidjen[v] = true;
    }
    if(!kraj_ulaza())
        return neispravan_ulaz();

    vector<int> boja = prvo_slobodno_bojenje(n, grane, redosled);
    if(boja.size() != redosled.size())
        return neispravan_rezultat();

    int broj_boja = 0;
    for(int c: boja) {
        if(c < 0 || c >= n)
            return neispravan_rezultat();
        broj_boja = max(broj_boja, c + 1);
        cout << c << ' ';
    }
    cout << '\n' << broj_boja << '\n';
}
