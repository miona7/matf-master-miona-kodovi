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

bool ucitaj_metriku(vector<vector<long long>>& d) {
    int n;
    if(!(cin >> n) || n < 1 || n > 40)
        return false;
    d.assign(n, vector<long long>(n));

    for(vector<long long>& red: d)
        for(long long& x: red)
            if(!(cin >> x) || x < 0 || x > 1000000)
                return false;

    // Dijagonala, pozitivnost, simetrija i nejednakost trougla.
    for(int i = 0; i < n; i++) {
        if(d[i][i] != 0)
            return false;
        for(int j = 0; j < n; j++) {
            if(i != j && d[i][j] == 0)
                return false;
            if(d[i][j] != d[j][i])
                return false;
            for(int k = 0; k < n; k++)
                if(d[i][j] > d[i][k] + d[k][j])
                    return false;
        }
    }
    return kraj_ulaza();
}

vector<int> prim_stablo(const vector<vector<long long>>& d) {
    int          n = d.size();
    vector<bool> u_stablu(n, false);
    vector<int>  roditelj(n, 0);

    // Na pocetku je grad 0 jedini moguci roditelj ostalih gradova.
    u_stablu[0]            = true;
    roditelj[0]            = -1;
    vector<long long> cena = d[0];

    for(int korak = 1; korak < n; korak++) {
        // TODO 1: Pronadji grad u izvan stabla sa najmanjom cenom.
        // Pregledaj indekse redom. Pri jednakosti zadrzi prvi.
        // Oznaci da je u sada u stablu.
        int u = -1;
        for(int v = 1; v < n; v++) {
            if(u_stablu[v]) {
                continue;
            }

            if(u == -1 || cena[v] < cena[u]) {
                u = v;
            }
        }

        u_stablu[u] = true;

        // TODO 2: Za svaki grad v koji jos nije u stablu proveri
        // da li je d[u][v] < cena[v]. Ako jeste, azuriraj i
        // cena[v] i roditelj[v]. Pri jednakosti zadrzi roditelja.
        for(int v = 1; v < n; v++) {
            if(!u_stablu[v] && d[u][v] < cena[v]) {
                cena[v]     = d[u][v];
                roditelj[v] = u;
            }
        }
    }

    return roditelj;
}

int main() {
    vector<vector<long long>> d;
    if(!ucitaj_metriku(d))
        return neispravan_ulaz();

    vector<int> roditelj = prim_stablo(d);
    int         n        = d.size();
    if(roditelj.size() != d.size() || roditelj[0] != -1)
        return neispravan_rezultat();

    long long tezina = 0;
    for(int v = 1; v < n; v++) {
        int u = roditelj[v];
        if(u < 0 || u >= n || u == v)
            return neispravan_rezultat();
        tezina += d[v][u];
    }

    for(int u: roditelj)
        cout << u << ' ';
    cout << '\n' << tezina << '\n';
}
