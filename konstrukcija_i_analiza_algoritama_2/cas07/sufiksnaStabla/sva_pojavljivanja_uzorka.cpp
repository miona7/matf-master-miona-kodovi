#include <iostream>
#include <map>
#include <vector>
#include <string>
#include <algorithm>
#include <iomanip>
#include <utility>

// Naivno kompresovano sufiksno stablo:
// Svaka ivica cuva [l, r) interval u originalnom stringu s.
/*
    EDGE (ivica) u sufiksnom stablu

    Ne čuvamo eksplicitno string na ivici,
    već samo interval [l, r) u originalnom stringu s.

    To omogućava:
    - manju potrošnju memorije
    - brže poređenje karaktera
*/
struct Edge {
    int to; // ID čvora do kog ivica vodi
    int l;  // početak podstringa u s (uključivo)
    int r;  // kraj podstringa u s (isključivo)
};

/*
    NODE (čvor) u sufiksnom stablu

    next:
        - mapa koja za svaki početni karakter ivice
          sadrži odgovarajuću ivicu

    suffix_index:
        - koristi se SAMO kod listova
        - predstavlja početni indeks sufiksa u originalnoj reči
        - za unutrašnje čvorove je -1
*/
struct Node {
    int                  id;
    std::map<char, Edge> next;              // map by first character on the edge
    int                  suffix_index = -1; // >=0 samo za listove
};

/*
    SUFFIX TREE – naivna (O(n^2)) konstrukcija

    - s: originalna reč + '$'
    - orig_len: dužina originalne reči BEZ '$'
*/
struct SuffixTree {
    std::string       s;
    int               orig_len;
    std::vector<Node> nodes;

    /*
           KONSTRUKTOR

           1) dodaje terminalni znak '$' ako ne postoji
           2) pamti dužinu originalne reči
           3) ubacuje sve sufikse jedan po jedan
       */
    SuffixTree(std::string str) : s(std::move(str)) {
        // ako nema $, dodaj
        if(s.find('$') == std::string::npos) {
            s.push_back('$');
        }

        orig_len = (int)s.size() - 1; //  OVDE SE DEFINIŠE

        nodes.reserve(2 * (int)s.size() + 5);
        nodes.push_back(Node{0, {}, -1}); // root

        for(int i = 0; i < (int)s.size(); i++) {
            insert_suffix(i);
        }
    }

    int new_node() {
        int id = (int)nodes.size();
        nodes.push_back(Node{id, {}, -1}); // eksplicitno
        return id;
    }

    // Uporedi s[a..] i s[b..] do razlike ili kraja; vraca LCP duzinu ali ogranicenu na maxLen
    int lcp_limited(int a, int b, int maxLen) const {
        int k = 0;
        while(k < maxLen && a + k < (int)s.size() && b + k < (int)s.size() &&
              s[a + k] == s[b + k]) {
            k++;
        }
        return k;
    }

    void insert_suffix(int start) {
        int v = 0; // root
        int i = start;

        while(i < (int)s.size()) {
            char c  = s[i];
            auto it = nodes[v].next.find(c);

            if(it == nodes[v].next.end()) {
                nodes[v].suffix_index = -1; // v više nije list

                int leaf                 = new_node();
                nodes[leaf].suffix_index = start;
                nodes[v].next[c]         = Edge{leaf, i, (int)s.size()};
                return;
            }

            // Postoji ivica
            Edge e       = it->second;
            int  edgeLen = e.r - e.l;

            // Koliko se poklapa duz ivice?
            int k = lcp_limited(i, e.l, edgeLen);

            if(k == edgeLen) {
                // Potpuno smo presli ivicu -> nastavi iz sledeceg cvora
                v = e.to;
                i += k;
                continue;
            }

            // Razlika u sred ivice -> split
            // Kreiramo novi unutrasnji cvor mid
            int mid = new_node();

            // Stara ivica v -c-> e.to se skracuje da ide do mid
            // a mid dobija nastavak ka starom detetu
            Edge oldChild = Edge{e.to, e.l + k, e.r}; // nastavak stare ivice

            // Update parent edge to go to mid and cover first part
            nodes[v].next[c] = Edge{mid, e.l, e.l + k};

            // Mid dobija staru granu ka starom detetu
            nodes[mid].next[s[oldChild.l]] = oldChild;

            // I dodajemo novu granu za ostatak sufiksa koji ubacujemo
            int leaf                  = new_node();
            nodes[leaf].suffix_index  = start;
            nodes[mid].next[s[i + k]] = Edge{leaf, i + k, (int)s.size()};
            return;
        }
    }

    void collect_leaves(int v, std::vector<int>& res) const {
        if(nodes[v].next.empty()) { // pravi list
            res.push_back(nodes[v].suffix_index);
            return;
        }
        for(const auto& kv: nodes[v].next) {
            collect_leaves(kv.second.to, res);
        }
    }

    // Funkcija za dopunu
    std::vector<int> find_occurrences(const std::string& pat) const {
        // Rezultat su početni indeksi svih pojava uzorka, poređani rastuće.
        // U ovoj vežbi prazan uzorak vraća prazan vektor.
        std::vector<int> positions;
        if(pat.empty()) {
            return positions;
        }
        int v = 0; // broj čvora u kome biramo sledeću ivicu
        int i = 0; // prvi nepročitani znak uzorka
        int m = pat.size();

        // TODO 1. Dok još ima znakova, potraži ivicu za pat[i] u nodes[v].next.
        while(i < m) {
            auto it = nodes[v].next.find(pat[i]);
            // Ako takve ivice nema, već možeš da vratiš prazan vektor.
            if(it == nodes[v].next.end()) {
                return positions;
            }

            // TODO 2. Oznaka pronađene ivice e je s[e.l:e.r], bez znaka na e.r.
            // Poredi od e.l; pri neslaganju prekini, a pri poklapanju pomeri i.
            Edge e = it->second;
            int  j = e.l;
            while(j < e.r && i < m) {
                if(s[j] != pat[i]) {
                    return positions;
                }
                j++;
                i++;
            }

            v = e.to;
        }

        // TODO 3. Proveri šta se prvo završilo. Ako je potrošen ceo uzorak,
        // collect_leaves(e.to, positions) nalazi sve njegove pojave, čak i
        // kada se poslednji znak uzorka nalazi usred oznake ivice.
        // Ako je ostalo znakova uzorka, nastavi iz čvora e.to.
        collect_leaves(v, positions);

        // TODO 4. Sortiraj positions pre povratka. Za banana i ana očekujemo
        // pozicije 1 i 3: dva pojavljivanja dele znak na indeksu 3.
        std::sort(positions.begin(), positions.end());

        return positions;
    }
};

int main() {
    std::string s, pat;
    std::getline(std::cin, s);
    std::getline(std::cin, pat);
    SuffixTree st(s);
    auto       positions = st.find_occurrences(pat);
    if(positions.empty()) {
        std::cout << -1;
    }

    for(std::size_t i = 0; i < positions.size(); ++i) {
        if(i) {
            std::cout << ' ';
        }
        std::cout << positions[i];
    }
    std::cout << '\n';
    return 0;
}
