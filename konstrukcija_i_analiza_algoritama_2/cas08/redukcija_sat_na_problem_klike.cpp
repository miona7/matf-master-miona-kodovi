#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
#include <cstdlib>
using namespace std;

// Osnova programa je pripremljena za radionicu prema skripti 09.
// Učitavanje, provere granica ulaza i ispis već su napisani.
int neispravan_ulaz() {
    cout << "NEISPRAVAN_ULAZ\n";
    return 0;
}
bool kraj_ulaza() {
    string visak;
    return !(cin >> visak);
}

// Literal x_i zapisujemo brojem i, a njegovu negaciju brojem -i.
bool ucitaj_formulu(int& n, vector<vector<int>>& formula, bool neprazne = false) {
    int m;
    if(!(cin >> n >> m) || n < 0 || n > 30 || m < 0 || m > 30)
        return false;
    formula.clear();
    int ukupno = 0;
    for(int i = 0; i < m; i++) {
        int duzina;
        if(!(cin >> duzina) || duzina < 0 || duzina > 30 || (neprazne && duzina == 0))
            return false;
        ukupno += duzina;
        if(ukupno > 120)
            return false;
        vector<int> klauza(duzina);
        for(int j = 0; j < duzina; j++) {
            if(!(cin >> klauza[j]) || klauza[j] == 0 || klauza[j] < -n || klauza[j] > n)
                return false;
        }
        formula.push_back(klauza);
    }
    return true;
}

void ispisi_graf(const vector<vector<int>>& g, int k) {
    int n = (int)g.size();
    for(int i = 0; i < n; i++) {
        if((int)g[i].size() != n) {
            cout << "NEISPRAVAN_REZULTAT\n";
            return;
        }
    }
    int m = 0;
    for(int i = 0; i < n; i++)
        for(int j = i + 1; j < n; j++)
            if(g[i][j])
                m++;
    cout << n << ' ' << m << ' ' << k << '\n';
    for(int i = 0; i < n; i++)
        for(int j = i + 1; j < n; j++) {
            if(g[i][j])
                cout << i << ' ' << j << '\n';
        }
}

vector<vector<int>> sat_u_kliku(const vector<vector<int>>& formula) {
    vector<int> literal, klauza;
    // TODO 1. U dva paralelna vektora upiši literal svake POJAVE i broj njene klauze.
    for(int i = 0; i < formula.size(); i++) {
        for(int j = 0; j < formula[i].size(); j++) {
            literal.push_back(formula[i][j]);
            klauza.push_back(i);
        }
    }

    // TODO 2. Napravi kvadratnu matricu nula za toliko čvorova.

    int                 n = literal.size();
    vector<vector<int>> g(n, vector<int>(n, 0));

    // TODO 3. Za svaki par u<v poveži ga ako klauza[u]!=klauza[v]
    //         i literal[u]!=-literal[v]. Upiši oba simetrična polja.
    // Ne spajaj pojave jednakih literala u isti čvor.
    for(int u = 0; u < n; u++) {
        for(int v = u + 1; v < n; v++) {
            if(klauza[u] != klauza[v] && literal[u] != -literal[v]) {
                g[u][v] = 1;
                g[v][u] = 1;
            }
        }
    }

    return g;
}

int main() {
    int                 n;
    vector<vector<int>> formula;
    if(!ucitaj_formulu(n, formula) || !kraj_ulaza())
        return neispravan_ulaz();
    int broj_pojava = 0;
    for(int i = 0; i < (int)formula.size(); i++)
        broj_pojava += (int)formula[i].size();
    if(broj_pojava > 40)
        return neispravan_ulaz();
    vector<vector<int>> g = sat_u_kliku(formula);
    ispisi_graf(g, (int)formula.size());
}
