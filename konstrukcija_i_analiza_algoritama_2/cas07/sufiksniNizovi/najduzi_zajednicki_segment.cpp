#include <iomanip>
#include <algorithm>
#include <iostream>
#include <numeric>
#include <string>
#include <utility>
#include <vector>

// U jednoj rundi sufiks opisujemo početkom i rangovima dve polovine.
struct SufiksZaSortiranje {
    int pocetak;
    int prvi_rang;
    int drugi_rang;
};

// Najpre poredimo prvi rang, a ako je jednak, drugi rang.
bool poredi_sufikse(const SufiksZaSortiranje& a, const SufiksZaSortiranje& b) {
    if(a.prvi_rang < b.prvi_rang) {
        return true;
    }
    if(a.prvi_rang > b.prvi_rang) {
        return false;
    }
    return a.drugi_rang < b.drugi_rang;
}

std::vector<int> sufiksni_niz(const std::string& s) {
    int              n = s.size();
    std::vector<int> sa(n);
    std::vector<int> rang(n);

    // Pre prve runde svaki blok ima jedan znak.
    for(int i = 0; i < n; i++) {
        sa[i]   = i;
        rang[i] = (unsigned char)s[i];
    }

    if(n == 0) {
        return sa;
    }

    for(int k = 1; k < n; k = k * 2) {
        std::vector<SufiksZaSortiranje> sufiksi(n);
        for(int i = 0; i < n; i++) {
            sufiksi[i].pocetak    = i;
            sufiksi[i].prvi_rang  = rang[i];
            sufiksi[i].drugi_rang = -1;
            if(i + k < n) {
                sufiksi[i].drugi_rang = rang[i + k];
            }
        }

        // Par rangova određuje poredak blokova dužine najviše 2*k.
        sort(sufiksi.begin(), sufiksi.end(), poredi_sufikse);
        for(int r = 0; r < n; r++) {
            sa[r] = sufiksi[r].pocetak;
        }

        // Jednaki parovi dobijaju isti rang. Stare rangove još ne menjamo.
        std::vector<int> novi_rang(n);
        int              trenutni_rang = 0;
        novi_rang[sa[0]]               = 0;
        for(int r = 1; r < n; r++) {
            if(sufiksi[r].prvi_rang != sufiksi[r - 1].prvi_rang ||
               sufiksi[r].drugi_rang != sufiksi[r - 1].drugi_rang) {
                trenutni_rang++;
            }
            novi_rang[sa[r]] = trenutni_rang;
        }
        rang = novi_rang;

        // Kada su svi rangovi različiti, poredak sufiksa je konačan.
        if(trenutni_rang == n - 1) {
            break;
        }
    }
    return sa;
}

std::vector<int> lcp_niz(const std::string& s, const std::vector<int>& sa) {
    int              n = s.size();
    std::vector<int> rang(n);
    std::vector<int> lcp(n, 0);

    // rang[i] je mesto u SA sufiksa koji počinje na poziciji i.
    for(int r = 0; r < n; r++) {
        rang[sa[r]] = r;
    }

    int h = 0;
    for(int i = 0; i < n; i++) {
        int r = rang[i];
        if(r == 0) {
            // Prvi sufiks nema prethodnika, pa ostaje LCP[0] = 0.
            h = 0;
            continue;
        }

        int j = sa[r - 1];
        // Prvih h znakova već se poklapa. Proveravamo samo nastavak.
        while(i + h < n && j + h < n && s[i + h] == s[j + h]) {
            h++;
        }
        lcp[r] = h;

        // Posle pomeranja početka za jedan ostaje bar h-1 poznatih znakova.
        if(h > 0) {
            h--;
        }
    }
    return lcp;
}

std::string zajednicki_segment(const std::string& a, const std::string& b) {
    if(a.empty() || b.empty()) {
        return "";
    }

    // TODO 1. Spoji tekstove razdelnikom (npr. char(1), izvan dozvoljenog ASCII ulaza).
    std::string t = a + char(1) + b;
    // TODO 2. Izgradi SA i LCP združene niske. Odredi poreklo sufiksa poredeći
    //         njegov početak sa indeksom razdelnika, a sam razdelnik preskoči.
    auto sa  = sufiksni_niz(t);
    auto lcp = lcp_niz(t, sa);

    int best_start = 0;
    int best_len   = 0;

    for(int r = 1; r < t.size(); r++) {
        // TODO 3. Obilazi susedne parove rangova različitog porekla i pamti najveći LCP.
        // TODO 4. Izdvoji najbolji segment. Za prazan ili disjunktan ulaz vrati prazan tekst.

        int i = sa[r - 1];
        int j = sa[r];

        if(i == a.size() || j == a.size()) {
            continue;
        }

        bool diff = (i < a.size() && j > a.size()) || (j < a.size() && i > a.size());

        if(diff && lcp[r] > best_len) {
            best_len   = lcp[r];
            best_start = j;
        }
    }

    // Primer: xabxa i babxa imaju zajednički segment abxa.
    return t.substr(best_start, best_len);
}

int main() {
    std::string s, p;
    std::getline(std::cin, s);
    std::getline(std::cin, p);
    std::string odgovor = zajednicki_segment(s, p);
    std::cout << quoted(odgovor);
    std::cout << '\n';
}
