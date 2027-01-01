#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>

using namespace std;

int rand100() { // vraca slucajan broj od 1 do 100
    return rand() % 100 + 1;
}

// (a) generisanje x,y,z sa zadatim verovatnocama (5 poena)
int random_xyz(int x, int y, int z, int px, int py, int pz) {
    // DOPUNA
    int rez = rand100();

    if(rez <= px) {
        return x;
    } else if(rez <= px + py) {
        return y;
    } else {
        return z;
    }
}

// (b) opsti slucaj za n vrednosti (5 poena)
int random_n(const vector<int>& values, const vector<int>& p) {
    // DOPUNA
    // std::vector<int> tmp(p.size(), 0);
    // tmp[0] = p[0];

    // for(int i = 1; i < p.size(); i++) {
    //     tmp[i] = tmp[i-1] + p[i];
    // }

    // int rez = rand100();

    // for(int i = 0; i < p.size(); i++) {
    //     if(rez <= tmp[i]) {
    //         return values[i];
    //     }
    // }

    int rez  = rand100();
    int suma = 0;

    for(int i = 0; i < values.size(); i++) {
        suma += p[i];
        if(rez <= suma) {
            return values[i];
        }
    }

    return values.back();
}

int main() {
    srand(time(NULL));

    cout << "Primer (a):\n";

    for(int i = 0; i < 10; i++) {
        cout << random_xyz(1, 2, 3, 20, 30, 50) << " ";
    }

    cout << "\n\nPrimer (b):\n";

    vector<int> values = {10, 20, 30, 40};
    vector<int> prob   = {10, 20, 30, 40};

    for(int i = 0; i < 10; i++) {
        cout << random_n(values, prob) << " ";
    }

    cout << endl;

    return 0;
}
