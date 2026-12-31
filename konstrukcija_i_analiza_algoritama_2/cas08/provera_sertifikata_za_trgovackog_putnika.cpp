#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
#include <cstdlib>

// Osnova programa je pripremljena za radionicu prema skripti 09.
// Učitavanje, provere granica ulaza i ispis već su napisani.
int neispravan_ulaz() {
    std::cout << "NEISPRAVAN_ULAZ\n";
    return 0;
}
bool kraj_ulaza() {
    std::string visak;
    return !(std::cin >> visak);
}

bool proveri_turu(const std::vector<std::vector<long long>>& d, const std::vector<int>& put,
                  long long budzet) {
    int n = (int)d.size();
    // TODO 1. Mora biti tačno n oznaka. Proveri opseg i da nema ponavljanja.
    if(put.size() != n) {
        return false;
    }

    std::vector<bool> vidjen(n, false);
    for(int i = 0; i < n; i++) {
        if(put[i] < 0 || put[i] >= n || vidjen[put[i]]) {
            return false;
        }
        vidjen[put[i]] = true;
    }

    // TODO 2. Za n=0 vrati true: prazan obilazak ima cenu 0.
    if(n == 0) {
        return true;
    }

    // TODO 3. Saberi cene između uzastopnih gradova u promenljivu long long.
    long long zbir = 0;
    for(int i = 1; i < n; i++) {
        zbir += d[put[i - 1]][put[i]];
    }

    // TODO 4. Dodaj d[put[n-1]][put[0]] za povratak na početak.
    zbir += d[put[n - 1]][put[0]];

    // TODO 5. Uporedi ceo zbir sa budzet.
    return zbir <= budzet;
}

int main() {
    int n;
    if(!(std::cin >> n) || n < 0 || n > 60) {
        return neispravan_ulaz();
    }

    std::vector<std::vector<long long>> d(n, std::vector<long long>(n));

    for(int i = 0; i < n; i++) {
        for(int j = 0; j < n; j++) {
            if(!(std::cin >> d[i][j]) || d[i][j] < 0 || d[i][j] > 1000000000) {
                return neispravan_ulaz();
            }
        }
    }

    for(int i = 0; i < n; i++) {
        for(int j = 0; j < n; j++) {
            if(d[i][j] != d[j][i] || (i == j && d[i][j] != 0)) {
                return neispravan_ulaz();
            }
        }
    }

    long long budzet;
    int       r;
    if(!(std::cin >> budzet >> r) || budzet < 0 || budzet > 1000000000000000LL || r < 0 ||
       r > 120) {
        return neispravan_ulaz();
    }

    std::vector<int> put(r);

    for(int i = 0; i < r; i++) {
        if(!(std::cin >> put[i])) {
            return neispravan_ulaz();
        }
    }

    if(!kraj_ulaza()) {
        return neispravan_ulaz();
    }

    std::cout << (proveri_turu(d, put, budzet) ? "DA" : "NE") << '\n';
}
