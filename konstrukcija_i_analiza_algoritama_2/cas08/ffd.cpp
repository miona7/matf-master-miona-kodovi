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

vector<int> opadajuci_prvi(vector<int> a, int kapacitet) {
    vector<int> kutije;
    // TODO 1. Sortiraj a nerastuće (sort, pa reverse).
    std::sort(a.begin(), a.end());
    std::reverse(a.begin(), a.end());

    // TODO 2. Obiđi predmete u sortiranom redosledu.
    // TODO 3. Od početka pronađi PRVU kutiju sa dovoljno mesta.
    // TODO 4. Uvećaj njenu popunjenost ili dodaj novu kutiju sa tim predmetom.
    // Vraćaš popunjenosti kutija po redosledu otvaranja, ne samo njihov broj.
    // Prazan niz predmeta daje prazan vektor. Kapacitet se ne sme prekoračiti.
    for(int i = 0; i < a.size(); i++) {
        bool ubacen = false;
        for(int j = 0; j < kutije.size(); j++) {
            if(kutije[j] + a[i] <= kapacitet) {
                kutije[j] += a[i];
                ubacen = true;
                break;
            }
        }
        if(!ubacen) {
            kutije.push_back(a[i]);
        }
    }

    return kutije;
}

int main() {
    int n, kapacitet;
    if(!(cin >> n >> kapacitet) || n < 0 || n > 200 || kapacitet < 1 || kapacitet > 1000000000)
        return neispravan_ulaz();
    vector<int> a(n);
    for(int i = 0; i < n; i++) {
        if(!(cin >> a[i]) || a[i] < 1 || a[i] > kapacitet)
            return neispravan_ulaz();
    }
    if(!kraj_ulaza())
        return neispravan_ulaz();
    vector<int> kutije = opadajuci_prvi(a, kapacitet);
    cout << kutije.size() << '\n';
    for(int i = 0; i < (int)kutije.size(); i++) {
        if(i)
            cout << ' ';
        cout << kutije[i];
    }
    cout << '\n';
}
