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

    // U stablu je samo grad 0. Do svakog grada v vodi grana 0-v.
    u_stablu[0]            = true;
    roditelj[0]            = -1;
    vector<long long> cena = d[0];

    for(int korak = 1; korak < n; korak++) {
        // Dodaj grad u sa najjeftinijom vezom do stabla.
        int u = -1;
        for(int v = 1; v < n; v++) {
            if(u_stablu[v])
                continue;
            if(u == -1 || cena[v] < cena[u])
                u = v;
        }
        u_stablu[u] = true;

        // Moze li neki preostali grad v jeftinije preko u?
        for(int v = 1; v < n; v++) {
            if(!u_stablu[v] && d[u][v] < cena[v]) {
                cena[v]     = d[u][v];
                roditelj[v] = u;
            }
        }
    }
    return roditelj;
}

void preorder(int grad, const vector<vector<int>>& deca, vector<int>& tura) {
    // TODO 1: Dodaj grad na kraj ture. Za svako dete iz deca[grad]
    // rekurzivno pozovi preorder nad istom turom.
    tura.push_back(grad);

    for(int dete: deca[grad]) {
        preorder(dete, deca, tura);
    }
}

vector<int> priblizna_tura(const vector<vector<long long>>& d) {
    int                 n        = d.size();
    vector<int>         roditelj = prim_stablo(d);
    vector<vector<int>> deca(n);

    // TODO 2: Za svaki grad v od 1 do n-1 dodaj v u listu
    // dece njegovog roditelja. Koren 0 preskacemo.
    for(int v = 1; v < n; v++) {
        deca[roditelj[v]].push_back(v);
    }

    vector<int> tura;
    // TODO 3: Pozovi preorder iz grada 0. Kada se obilazak zavrsi,
    // dodaj jos jednu nulu na kraj ture.

    preorder(0, deca, tura);

    tura.push_back(0);

    return tura;
}

int main() {
    vector<vector<long long>> d;
    if(!ucitaj_metriku(d))
        return neispravan_ulaz();

    vector<int> tura = priblizna_tura(d);
    int         n    = d.size();
    if(tura.size() != d.size() + 1 || tura[0] != 0 || tura[n] != 0)
        return neispravan_rezultat();

    vector<bool> vidjen(n, false);
    for(int i = 0; i < n; i++) {
        int v = tura[i];
        if(v < 0 || v >= n || vidjen[v])
            return neispravan_rezultat();
        vidjen[v] = true;
    }

    long long cena = 0;
    for(int i = 0; i < n; i++)
        cena += d[tura[i]][tura[i + 1]];

    for(int grad: tura)
        cout << grad << ' ';
    cout << '\n' << cena << '\n';
}
