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

// Literal x_i zapisujemo brojem i, a njegovu negaciju brojem -i.
bool ucitaj_formulu(int& n, std::vector<std::vector<int>>& formula, bool neprazne = false) {
    int m;
    if(!(std::cin >> n >> m) || n < 0 || n > 30 || m < 0 || m > 30) {
        return false;
    }

    formula.clear();
    int ukupno = 0;
    for(int i = 0; i < m; i++) {
        int duzina;
        
        if(!(std::cin >> duzina) || duzina < 0 || duzina > 30 || (neprazne && duzina == 0)) {
            return false;
        }

        ukupno += duzina;
        if(ukupno > 120) {
            return false;
        }

        std::vector<int> klauza(duzina);

        for(int j = 0; j < duzina; j++) {
            if(!(std::cin >> klauza[j]) || klauza[j] == 0 || klauza[j] < -n || klauza[j] > n) {
                return false;
            }
        }
        formula.push_back(klauza);
    }
    return true;
}

bool proveri_sat(const std::vector<std::vector<int>>& formula, const std::vector<int>& vrednosti) {
    // Sertifikat je već zadat. Ne pokušavamo svih 2^n dodela.
    // TODO 1. Odbaci sertifikat ako neka vrednost nije 0 ili 1.
    for(int i = 0; i < vrednosti.size(); i++) {
        if(vrednosti[i] != 0 && vrednosti[i] != 1) {
            return false;
        }
    }

    // TODO 2. Za svaku klauzu počni sa "nije još zadovoljena".
    //         Za literal p>0 čitaj vrednosti[p-1].
    //         Za literal p<0 negiraj vrednosti[-p-1].
    for(auto clause : formula) {
        bool true_clause = false;
        for(auto literal : clause) {
            int ind = abs(literal) - 1;
            
            bool true_literal = (vrednosti[ind] == 1);

            if(literal < 0) {
                true_literal = !true_literal;
            }
            
            if(true_literal) {
                true_clause = true;
            }
        }

        // TODO 3. Ako nijedan literal klauze nije tačan, vrati false.
        //         Prazna klauza takođe mora dati false.

        if(!true_clause) {
            return false;
        }
    }

    // TODO 4. Tek kada su proverene sve klauze vrati true.
    //         Formula bez klauza daje true.
    return true;
}

int main() {
    int n;
    std::vector<std::vector<int>> formula;
    
    if(!ucitaj_formulu(n, formula)) {
        return neispravan_ulaz();
    }
    
    std::vector<int> vrednosti(n);
    for(int i = 0; i < n; i++) {
        if(!(std::cin >> vrednosti[i])) {
            return neispravan_ulaz();
        }
    }
    if(!kraj_ulaza()) {
        return neispravan_ulaz();
    }

    std::cout << (proveri_sat(formula, vrednosti) ? "DA" : "NE") << '\n';
}
