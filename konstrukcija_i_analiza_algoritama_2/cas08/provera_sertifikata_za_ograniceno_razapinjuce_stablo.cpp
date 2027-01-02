#include <iostream>
#include <vector>
#include <utility>
#include <algorithm>
#include <string>

using namespace std;

struct Graf {
    int                    n;
    vector<pair<int, int>> grane;
};

int neispravan_ulaz() {
    cout << "NEISPRAVAN_ULAZ\n";
    return 0;
}

bool kraj_ulaza() {
    string x;
    return !(cin >> x);
}

// Prost neusmeren graf, cvorovi 0,...,n-1. Redosled grana odredjuje njihove ID-jeve.
bool ucitaj_graf(Graf& g, int najvise_cvorova) {
    int m;
    if(!(cin >> g.n >> m) || g.n < 1 || g.n > najvise_cvorova || m < 0 || m > 15000)
        return false;
    g.grane.clear();
    vector<pair<int, int>> vidjene;
    for(int i = 0; i < m; i++) {
        int u, v;
        if(!(cin >> u >> v) || u < 0 || v < 0 || u >= g.n || v >= g.n || u == v)
            return false;
        if(u > v)
            swap(u, v);
        vidjene.push_back(make_pair(u, v));
        g.grane.push_back(make_pair(u, v));
    }
    sort(vidjene.begin(), vidjene.end());
    for(int i = 1; i < m; i++)
        if(vidjene[i] == vidjene[i - 1])
            return false;
    return true;
}

bool ucitaj_izbor(vector<int>& izbor) {
    int k;
    if(!(cin >> k) || k < 0 || k > 15000)
        return false;
    izbor.resize(k);
    for(int i = 0; i < k; i++)
        if(!(cin >> izbor[i]))
            return false;
    return true;
}

bool proveri_stablo(const Graf& g, const vector<int>& izbor, int D) {
    // TODO 1. Potrebno je n-1 RAZLICITIH grana, a D mora biti nenegativno.
    int n = izbor.size();
    if(n != g.n - 1 || D < 0) {
        return false;
    }

    // TODO 2. Proveri da je svaki ID u opsegu i da nije vec uzet.

    // TODO 3. Od izabranih grana napravi listu suseda i stepene.
    //         Ako neki IZABRANI stepen prelazi D, vrati false.

    vector<bool>        uzeta(g.grane.size(), false);
    vector<int>         stepen(g.n, 0);
    vector<vector<int>> susedi(g.n);
    for(int i = 0; i < n; i++) {
        int id = izbor[i];
        if(id < 0 || id >= g.grane.size() || uzeta[id]) {
            return false;
        }
        uzeta[id] = true;

        int u = g.grane[id].first;
        int v = g.grane[id].second;

        stepen[u]++;
        stepen[v]++;

        if(stepen[u] > D || stepen[v] > D) {
            return false;
        }

        susedi[u].push_back(v);
        susedi[v].push_back(u);
    }

    // TODO 4. BFS-om ili DFS-om proveri da su svi n cvorovi povezani.
    // n-1 razlicitih grana + povezanost => stablo; proveri oba uslova!
    vector<bool> posecen(g.n, false);
    vector<int>  red;

    posecen[0] = true;
    red.push_back(0);

    for(int i = 0; i < red.size(); i++) {
        int v = red[i];
        for(int j = 0; j < susedi[v].size(); j++) {
            int u = susedi[v][j];
            if(!posecen[u]) {
                posecen[u] = true;
                red.push_back(u);
            }
        }
    }

    return red.size() == g.n;

    // Za jedan cvor dovoljno je nula grana. Ne trazi drugi sertifikat.
}

int main() {
    Graf        g;
    int         D;
    vector<int> izbor;
    if(!ucitaj_graf(g, 5000) || !(cin >> D) || !ucitaj_izbor(izbor) || !kraj_ulaza())
        return neispravan_ulaz();
    cout << (proveri_stablo(g, izbor, D) ? "DA" : "NE") << '\n';
}
