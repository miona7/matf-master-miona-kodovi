#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
#include <cstdlib>
#include <numeric>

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

bool jednaka_particija(const vector<int>& a) {
    // TODO 1. Izračunaj zbir. Neparan zbir odmah daje false.
    long long zbir = 0;
    for(auto x: a) {
        zbir += x;
    }

    if(zbir % 2 == 1) {
        return false;
    }

    // TODO 2. Cilj je zbir/2. Napravi niz moze[0..cilj], početno samo moze[0]=1.
    long long   cilj = zbir / 2;
    vector<int> moze(cilj + 1);
    moze[0] = 1;

    // TODO 3. Za svaki predmet x obilazi s OD cilja NANIŽE do x.
    //         Ako je moze[s-x], postavi moze[s]=1.
    //         Naniže je obavezno da isti predmet ne bi bio uzet više puta.
    for(int i = 0; i < a.size(); i++) {
        int x = a[i];
        for(int s = cilj; s >= x; s--) {
            if(moze[s - x] == 1) {
                moze[s] = 1;
            }
        }
    }

    // TODO 4. Vrati da li je cilj dostižan. Prazan ulaz daje true.
    return moze[cilj];
}

int main() {
    int n;
    if(!(cin >> n) || n < 0 || n > 100)
        return neispravan_ulaz();
    vector<int> a(n);
    int         zbir = 0;
    for(int i = 0; i < n; i++) {
        if(!(cin >> a[i]) || a[i] < 0 || a[i] > 200000)
            return neispravan_ulaz();
        zbir += a[i];
        if(zbir > 200000)
            return neispravan_ulaz();
    }
    if(!kraj_ulaza())
        return neispravan_ulaz();
    cout << (jednaka_particija(a) ? "DA" : "NE") << '\n';
}
