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

vector<vector<int>> svedi_na_3sat(const vector<vector<int>>& formula, int& broj_promenljivih) {
    vector<vector<int>> rezultat;
    // TODO 1. Prođi kroz klauze u istom redosledu.
    // Za [x] uvedi y,z i dodaj [x,y,z], [x,-y,z], [x,y,-z], [x,-y,-z].
    // Za [x1,x2] uvedi z i dodaj [x1,x2,z], [x1,x2,-z].
    // Za tri literala prepiši klauzu bez promene redosleda.

    // TODO 2. Za k>=4 uvedi k-3 promenljive y1,...,y(k-3).
    // Prva klauza je [x1,x2,y1]. Srednje su [xi,-y(i-2),y(i-1)]
    // za i=3,...,k-2. Poslednja je [x(k-1),xk,-y(k-3)].

    // TODO 3. Brojač broj_promenljivih uvećaj pri dodeli svakog novog broja.
    // Nove promenljive ne smeju se deliti između različitih klauza.
    // Indeksi vektora počinju od 0, dok gornje oznake x1,... počinju od 1.

    for(auto klauza: formula) {
        int k = klauza.size();
        if(k == 1) {
            int y = ++broj_promenljivih;
            int z = ++broj_promenljivih;

            rezultat.push_back({klauza[0], y, z});
            rezultat.push_back({klauza[0], -y, z});
            rezultat.push_back({klauza[0], y, -z});
            rezultat.push_back({klauza[0], -y, -z});
        } else if(k == 2) {
            int z = ++broj_promenljivih;

            rezultat.push_back({klauza[0], klauza[1], z});
            rezultat.push_back({klauza[0], klauza[1], -z});
        } else if(k == 3) {
            rezultat.push_back(klauza);
        } else {
            vector<int> y(k - 3);
            for(int i = 0; i < k - 3; i++) {
                y[i] = ++broj_promenljivih;
            }

            rezultat.push_back({klauza[0], klauza[1], y[0]});

            for(int i = 2; i < k - 2; i++) {
                rezultat.push_back({klauza[i], -y[i - 2], y[i - 1]});
            }

            rezultat.push_back({klauza[k - 2], klauza[k - 1], -y[k - 4]});
        }
    }

    return rezultat;
}

int main() {
    int                 n;
    vector<vector<int>> formula;
    if(!ucitaj_formulu(n, formula, true) || !kraj_ulaza())
        return neispravan_ulaz();
    vector<vector<int>> nova = svedi_na_3sat(formula, n);
    cout << n << ' ' << nova.size() << '\n';
    for(int i = 0; i < (int)nova.size(); i++) {
        cout << nova[i].size();
        for(int j = 0; j < (int)nova[i].size(); j++)
            cout << ' ' << nova[i][j];
        cout << '\n';
    }
}
