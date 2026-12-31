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

    int edge_real_length(const Edge& e) const {
        int len = 0;
        for(int i = e.l; i < e.r; i++) {
            if(s[i] == '#' || s[i] == '$') {
                break;
            }
            len++;
        }
        return len;
    }

    void mark_nodes(int v, int split_pos) {
        // ako je list
        nodes[v].has1 = nodes[v].has2 = false;
        if(nodes[v].next.empty()) {
            int idx = nodes[v].suffix_index;
            if(idx < split_pos) {
                nodes[v].has1 = true;
            } else if(idx > split_pos && idx < orig_len) {
                nodes[v].has2 = true;
            }
            return;
        }

        // unutrasnji cvor
        for(const auto& kv: nodes[v].next) {
            int child = kv.second.to;
            mark_nodes(child, split_pos);

            // propagacija oznaka nagore
            nodes[v].has1 |= nodes[child].has1;
            nodes[v].has2 |= nodes[child].has2;
        }
    }

    // Funkcija za dopunu
    void lcs_find_dfs(int v, int depth, int& best_len, int& best_node) const {
        // Stablo je izgrađeno za A#B$. Funkcija mark_nodes je već popunila
        // has1 i has2 prema početnim indeksima listova. depth broji obične
        // znakove od korena do v. Najbolji čvor i dužinu delimo po referenci.
        // TODO 1. Proveri da li je v unutrašnji čvor različit od korena i
        // da li se njegova putanja javlja i u A i u B. Koje dve oznake to dokazuju?
        // TODO 2. Ako je taj zajednički deo duži od dosadašnjeg, ažuriraj
        // i best_len i best_node. Pri izjednačenju smeš zadržati prethodni.
        if(v != 0 && !nodes[v].next.empty()) {
            if(nodes[v].has1 && nodes[v].has2 && depth > best_len) {
                best_len  = depth;
                best_node = v;
            }
        }

        for(std::map<char, Edge>::const_iterator it = nodes[v].next.begin();
            it != nodes[v].next.end(); it++) {
            Edge e = it->second;
            // TODO 3. Pozovi edge_real_length(e) da saznaš koliko običnih
            // znakova dolazi pre prvog graničnika. Nastavi kroz e.to ako je
            // doprinos pozitivan. Novu dubinu prosledi samo tom detetu.
            int edge_length = edge_real_length(e);
            if(edge_length > 0) {
                int child_length = depth + edge_length;
                lcs_find_dfs(e.to, child_length, best_len, best_node);
            }
        }
        // Provera: A = "xabxa", B = "babxa" daju dubinu 4 za putanju "abxa".
    }

    std::pair<int, int> longest_common_substring_pos_len() const {
        int best_len  = 0;
        int best_node = -1;

        // pronalazak cvor-a sa najvecom dubinom
        lcs_find_dfs(0, 0, best_len, best_node);

        if(best_node == -1) {
            return {-1, 0};
        }

        // spustamo se do nekog lista ispod tog cvora
        int v = best_node;
        while(!nodes[v].next.empty()) {
            v = nodes[v].next.begin()->second.to;
        }

        int start_pos = nodes[v].suffix_index;
        return {start_pos, best_len};
    }
};

int main() {
    std::string a, b;
    std::getline(std::cin, a);
    std::getline(std::cin, b);
    std::string combined = a + "#" + b;
    SuffixTree  st(combined);
    st.mark_nodes(0, (int)a.size());
    auto [i, length] = st.longest_common_substring_pos_len();
    std::cout << std::quoted(length ? combined.substr(i, length) : std::string()) << '\n';
    return 0;
}
