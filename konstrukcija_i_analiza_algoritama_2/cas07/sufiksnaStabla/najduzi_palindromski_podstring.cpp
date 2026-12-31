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
    std::map<char, Edge> next;                 // map by first character on the edge
    int                  suffix_index = -1;    // >=0 samo za listove
    bool                 has1         = false; // ima list iz s1 u podstablu
    bool                 has2         = false; // ima list iz s2 u podstablu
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

    // LCP dva različita sufiksa u stablu teksta a#reverse(a)$.
    // Dok se sledeći znakovi poklapaju, oba sufiksa prolaze celom istom ivicom.
    int suffix_lcp(int i, int j) const {
        if(i == j) {
            return (int)s.size() - i;
        }

        int v       = 0;
        int matched = 0;
        while(i < (int)s.size() && j < (int)s.size() && s[i] == s[j]) {
            const Edge& e      = nodes[v].next.at(s[i]);
            int         length = e.r - e.l;
            matched += length;
            i += length;
            j += length;
            v = e.to;
        }

        return matched;
    }

    // Funkcija za dopunu
    std::string longest_palindrome(const std::string& a) const {
        // Stablo već predstavlja a + "#" + b + "$", gde je b = reverse(a).
        // i i j su LOKALNI počeci u a i b. Za ogledalski segment važi i+j+L=n.
        // suffix_lcp traži GLOBALNE indekse u zajedničkom tekstu.
        int n          = (int)a.size();
        int base       = n + 1; // početak b u zajedničkom tekstu
        int best_start = 0;
        int best_len   = 0;
        for(int i = 0; i < n; i++) {
            for(int j = 0; j < n; j++) {
                // TODO 1. Izračunaj L = n-i-j. Preskoči par ako L <= 0.
                int L = n - i - j;
                if(L <= 0) {
                    continue;
                }
                // TODO 2. Izračunaj h = suffix_lcp(i, base+j).
                //         h je dužina celog zajedničkog prefiksa ovih sufiksa.
                int h = suffix_lcp(i, base + j);

                // TODO 3. Prihvati prvih L znakova ako L <= h.
                //         Ako je L veće od best_len, zapamti i i L.
                if(L <= h && L > best_len) {
                    best_len   = L;
                    best_start = i;
                }

                // Primer: a="aaaa", i=1, j=1 daje L=2 i h=3.
                // Prihvatamo "aa"; nije neophodno da L bude jednako h.
            }
        }
        // Za prazan ulaz petlje se preskaču i vraća se "".
        return a.substr(best_start, best_len);
    }
};

int main() {
    std::string a;
    std::getline(std::cin, a);
    std::string b = "";
    int         n = (int)a.size();
    for(int i = n - 1; i >= 0; i--) {
        b += a[i];
    }
    // Zajedničko stablo za a i b, gde je b obrnuta kopija a.
    SuffixTree st(a + "#" + b + "$");
    std::cout << std::quoted(st.longest_palindrome(a)) << '\n';
    return 0;
}
