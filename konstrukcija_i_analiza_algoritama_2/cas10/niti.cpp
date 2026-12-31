#include <iostream>
#include <thread>
#include <vector>

using namespace std;

vector<int> rasporedi(int n, int p) {
    vector<int>    vlasnik(n, -1);
    vector<thread> niti;

    for(int t = 0; t < p; ++t) {
        // TODO 1. Pokreni jednu nit za radnika t.
        // Koristi niti.emplace_back i lambda izraz [&, t].

        // TODO 2. Unutar niti obradi poslove t, t + p, t + 2*p, ...
        // Za svaki takav posao i upiši t u vlasnik[i].

        niti.emplace_back([&, t]() {
            for(int i = t; i < n; i += p) {
                vlasnik[i] = t;
            }
        });
    }

    // TODO 3. Prođi kroz niti po referenci i za svaku pozovi join().
    // Sve niti moraju završiti rad pre povratka iz funkcije.

    for(auto& nit: niti) {
        nit.join();
    }

    return vlasnik;
}

int main() {
    int n, p;
    if(!(cin >> n >> p) || n < 1 || n > 24 || p < 1 || p > 4 || p > n) {
        cerr << "Potrebno je 1 <= n <= 24 i 1 <= p <= min(4, n).\n";
        return 1;
    }

    vector<int> vlasnik = rasporedi(n, p);
    for(int t: vlasnik)
        cout << t << ' ';
    cout << '\n';
}