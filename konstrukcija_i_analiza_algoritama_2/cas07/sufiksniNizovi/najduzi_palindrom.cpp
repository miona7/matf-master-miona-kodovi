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
        std::sort(sufiksi.begin(), sufiksi.end(), poredi_sufikse);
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

// Pripremljena pomoćna klasa: lcp(i, j) vraća dužinu zajedničkog
// prefiksa sufiksa koji počinju na pozicijama i i j u združenoj niski.
// Tabela minimuma se gradi za O(m log m), a svaki upit traje O(1).
class UpitiLCP {
    int                           n;
    std::vector<int>              rang;
    std::vector<int>              logaritam;
    std::vector<int>              stepen_dvojke;
    std::vector<std::vector<int>> minimum;

public:
    UpitiLCP(const std::string& t) {
        n                   = t.size();
        std::vector<int> sa = sufiksni_niz(t);
        rang.resize(n);
        for(int r = 0; r < n; r++) {
            rang[sa[r]] = r;
        }

        logaritam.assign(n + 1, 0);
        for(int duzina = 2; duzina <= n; duzina++) {
            logaritam[duzina] = logaritam[duzina / 2] + 1;
        }

        // Nivo 0 sadrži minimume blokova od jednog elementa, tj. sam LCP.
        minimum.push_back(lcp_niz(t, sa));
        stepen_dvojke.push_back(1);
        int duzina_bloka = 2;
        int nivo         = 1;
        while(duzina_bloka <= n) {
            std::vector<int> red(n - duzina_bloka + 1);
            int              polovina = duzina_bloka / 2;
            for(int r = 0; r + duzina_bloka <= n; r++) {
                int levi  = minimum[nivo - 1][r];
                int desni = minimum[nivo - 1][r + polovina];
                red[r]    = std::min(levi, desni);
            }
            minimum.push_back(red);
            stepen_dvojke.push_back(duzina_bloka);
            duzina_bloka = duzina_bloka * 2;
            nivo++;
        }
    }

    int lcp(int i, int j) const {
        if(i == j) {
            return n - i;
        }
        int levi  = rang[i];
        int desni = rang[j];
        if(levi > desni) {
            std::swap(levi, desni);
        }

        // Tražimo minimum u LCP[levi+1], ..., LCP[desni].
        // Dva bloka jednake dužine zajedno pokrivaju ceo ovaj interval.
        int nivo          = logaritam[desni - levi];
        int blok          = stepen_dvojke[nivo];
        int prvi_minimum  = minimum[nivo][levi + 1];
        int drugi_minimum = minimum[nivo][desni - blok + 1];
        return std::min(prvi_minimum, drugi_minimum);
    }
};

std::string najduzi_palindrom(const std::string& a) {
    if(a.empty()) {
        return "";
    }

    // Svođenje: b = reverse(a), zajednički tekst je a + "#" + b + "$".
    // i i j su LOKALNI počeci celih segmenata u a i b.
    // Za ogledalske položaje mora važiti i + j + L = n.

    // TODO 1. Obrni a običnom petljom i formiraj zajednički tekst.
    //         Ako ulaz sadrži # ili $, koristi char(1) i char(2) za graničnike.
    std::string t = a + char(1);
    for(int i = a.size() - 1; i >= 0; i--) {
        t.push_back(a[i]);
    }
    t.push_back(char(2));

    // TODO 2. Napravi UpitiLCP indeks. Druga kopija počinje na base=n+1.
    UpitiLCP indeks(t);
    int      base       = a.size() + 1;
    int      best_start = 0;
    int      best_len   = 0;

    // TODO 3. Dvema petljama prođi kroz sve parove 0 <= i,j < n.
    //         Izračunaj L=n-i-j. Ako je L <= 0, preskoči taj par.

    for(int i = 0; i < a.size(); i++) {
        for(int j = 0; j < a.size(); j++) {
            int L = a.size() - i - j;
            if(L <= 0) {
                continue;
            }
            // TODO 4. Izračunaj h=indeks.lcp(i,base+j). Upit traži GLOBALNE indekse.
            //         Prihvati prvih L znakova ako L <= h i ažuriraj najbolji rezultat.

            int h = indeks.lcp(i, base + j);
            if(L <= h && L > best_len) {
                best_len   = L;
                best_start = i;
            }
        }
    }

    // TODO 5. Vrati segment a.substr(pocetak,duzina). Za prazan ulaz vrati "".
    // Primer: a="aaaa", i=1, j=1 daje L=2 < h=3; "aa" je prihvatljivo.
    // Za banana najveće L je 5: i=1, j=0 i rezultat anana.
    return a.substr(best_start, best_len);
}

int main() {
    std::string a;
    std::getline(std::cin, a);
    std::string odgovor = najduzi_palindrom(a);
    std::cout << quoted(odgovor);
    std::cout << '\n';
}
