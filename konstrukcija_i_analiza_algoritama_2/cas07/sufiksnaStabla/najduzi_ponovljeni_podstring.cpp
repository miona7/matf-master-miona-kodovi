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

    // Funkcija za dopunu
    void longest_repeat_dfs(int v, int depth, int& best_len, int& best_node) const {
        // depth je broj pročitanih znakova od korena do v. best_len i
        // best_node dele svi pozivi, pa ih unutar rekurzije ne inicijalizujemo.
        // TODO 1. Razmotri v ako je unutrašnji čvor različit od korena.
        // Svaki list ispod v predstavlja drugačiju početnu poziciju. Zato
        // oznaka puta do grananja ima bar dve pojave, čak i kada se preklapaju.
        if(v != 0 && !nodes[v].next.empty()) {
            if(depth > best_len) {
                best_len  = depth;
                best_node = v;
            }
        }

        // TODO 2. Ako depth poboljšava best_len, sačuvaj i dužinu i ID čvora.
        // Za "aaaa" najduža ponovljena niska je "aaa" (početni indeksi 0 i 1).
        for(std::map<char, Edge>::const_iterator it = nodes[v].next.begin();
            it != nodes[v].next.end(); it++) {
            Edge e = it->second;

            // TODO 3. Poseti e.to. Dubini roditelja dodaj dužinu oznake ove
            // ivice [e.l,e.r). Drugom detetu ponovo polazi od iste depth.

            int edge_length  = e.r - e.l;
            int child_length = depth + edge_length;

            longest_repeat_dfs(e.to, child_length, best_len, best_node);
        }
        // Gotov deo programa preko lista ispod best_node izvlači sam podstring.
    }

    std::pair<int, int> longest_repeated_substring_pos_len() const {
        int best_len  = 0;
        int best_node = -1;

        longest_repeat_dfs(0, 0, best_len, best_node);

        if(best_node == -1) {
            return {-1, 0};
        }

        // spusti se do nekog lista ispod best_node
        int v = best_node;
        while(!nodes[v].next.empty()) {
            v = nodes[v].next.begin()->second.to;
        }

        int start_pos = nodes[v].suffix_index;
        return {start_pos, best_len};
    }
};

int main() {
    std::string s;
    std::getline(std::cin, s);
    SuffixTree st(s);
    auto [i, length] = st.longest_repeated_substring_pos_len();
    std::cout << std::quoted(length ? s.substr(i, length) : std::string()) << '\n';
    return 0;
}
