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

vector<int> naredni_odgovarajuci(vector<int> a, int kapacitet) {
    vector<int> kutije;
    // TODO 1. Obiđi predmete u ulaznom redosledu.
    // TODO 2. Proveri SAMO poslednju kutiju; ranije kutije se ne koriste ponovo.
    // TODO 4. Uvećaj njenu popunjenost ili dodaj novu kutiju sa tim predmetom.
    // Vraćaš popunjenosti kutija po redosledu otvaranja, ne samo njihov broj.
    // Prazan niz predmeta daje prazan vektor. Kapacitet se ne sme prekoračiti.
    for(int i = 0; i < a.size(); i++) {
        if(!kutije.empty()) {
            int n = kutije.size();
            if(kutije[n - 1] + a[i] <= kapacitet) {
                kutije[n - 1] += a[i];
            } else {
                kutije.push_back(a[i]);
            }
        } else {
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
    vector<int> kutije = naredni_odgovarajuci(a, kapacitet);
    cout << kutije.size() << '\n';
    for(int i = 0; i < (int)kutije.size(); i++) {
        if(i)
            cout << ' ';
        cout << kutije[i];
    }
    cout << '\n';
}
