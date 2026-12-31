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

bool ucitaj_skupove(int& u, vector<vector<int>>& skupovi) {
    int m;
    if(!(cin >> u >> m))
        return false;
    if(u < 0 || u > 60 || m < 0 || m > 60)
        return false;

    skupovi.resize(m);
    for(vector<int>& skup: skupovi) {
        int k;
        if(!(cin >> k) || k < 0 || k > u)
            return false;
        skup.resize(k);
        vector<bool> vidjen(u, false);
        for(int& x: skup) {
            if(!(cin >> x) || x < 0 || x >= u)
                return false;
            if(vidjen[x])
                return false;
            vidjen[x] = true;
        }
    }
    return true;
}

vector<int> pohlepno_pokrivanje(int u, const vector<vector<int>>& skupovi) {
    vector<bool> pokriven(u, false);
    vector<int>  izbor;
    int          preostalo = u;
    int          m         = skupovi.size();

    while(preostalo > 0) {
        int najbolji = -1, najvise = 0;

        for(int i = 0; i < m; i++) {
            int novih = 0;
            // TODO 1: Za svaki x iz skupovi[i] uvecaj novih
            // samo ako x jos nije pokriven.
            for(int x: skupovi[i]) {
                if(!pokriven[x]) {
                    novih++;
                }
            }

            if(novih > najvise) {
                // TODO 2: Zapamti broj novih elemenata u najvise
                // i indeks ovog skupa u najbolji.
                najvise  = novih;
                najbolji = i;
            }
        }

        // Ako nema novih elemenata, pokrivanje nije moguce.
        if(najbolji == -1) {
            return {-1};
        }

        izbor.push_back(najbolji);
        // TODO 3: Za svaki x iz skupovi[najbolji] postavi
        // pokriven[x] na true. Brojac menjamo samo jednom, ispod.

        for(int x: skupovi[najbolji]) {
            pokriven[x] = true;
        }

        preostalo -= najvise;
    }

    return izbor;
}

int main() {
    int                 u;
    vector<vector<int>> skupovi;
    if(!ucitaj_skupove(u, skupovi) || !kraj_ulaza())
        return neispravan_ulaz();

    vector<int> izbor = pohlepno_pokrivanje(u, skupovi);
    if(izbor.size() == 1 && izbor[0] == -1) {
        cout << "NEMA_RESENJA\n";
        return 0;
    }

    cout << izbor.size() << '\n';
    for(int i: izbor)
        cout << i << ' ';
    cout << '\n';
}
