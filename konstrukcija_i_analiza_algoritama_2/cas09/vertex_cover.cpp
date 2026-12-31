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

// Svaka grana nosi i unapred izvucen broj r.
struct Grana {
    int u, v, r;
};

vector<int> pokrivac(const vector<int>& w, const vector<Grana>& grane) {
    vector<bool> uzet(w.size(), false);
    vector<int>  izbor;

    for(Grana g: grane) {
        // TODO 1: Ako je uzet g.u ili g.v, preskoci ovu granu.
        if(uzet[g.u] || uzet[g.v]) {
            continue;
        }
        // TODO 2: Ako je g.r < w[g.v], izaberi g.u. Inace izaberi g.v.
        // TODO 3: Oznaci izabrani cvor i dodaj ga na kraj niza izbor.
        if(g.r < w[g.v]) {
            uzet[g.u] = true;
            izbor.push_back(g.u);
        } else {
            uzet[g.v] = true;
            izbor.push_back(g.v);
        }
    }
    return izbor;
}

int main() {
    int n, m;
    if(!(cin >> n >> m) || n < 0 || n > 60 || m < 0 || m > 300)
        return neispravan_ulaz();
    vector<int> w(n);
    for(int& cena: w)
        if(!(cin >> cena) || cena < 1 || cena > 1000000)
            return neispravan_ulaz();
    vector<vector<bool>> postoji(n, vector<bool>(n, false));
    vector<Grana>        grane(m);
    for(Grana& g: grane) {
        if(!(cin >> g.u >> g.v >> g.r))
            return neispravan_ulaz();
        int u = g.u, v = g.v;
        if(u < 0 || u >= n || v < 0 || v >= n)
            return neispravan_ulaz();
        if(u == v || postoji[u][v])
            return neispravan_ulaz();
        postoji[u][v] = postoji[v][u] = true;
        if(g.r < 0 || g.r >= w[u] + w[v])
            return neispravan_ulaz();
    }
    if(!kraj_ulaza())
        return neispravan_ulaz();

    vector<int>  izbor = pokrivac(w, grane);
    vector<bool> vidjen(w.size(), false);
    int          cena = 0;
    for(int i: izbor) {
        if(i < 0 || i >= (int)w.size() || vidjen[i])
            return neispravan_rezultat();
        vidjen[i] = true;
        cena += w[i];
    }
    cout << izbor.size() << '\n';
    for(int i: izbor)
        cout << i << ' ';
    cout << '\n' << cena << '\n';
}
