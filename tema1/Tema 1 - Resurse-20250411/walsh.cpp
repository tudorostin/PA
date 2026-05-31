#include <iostream>
#include <fstream>
#include <cmath>
using namespace std;

int get_value(int size, int x, int y) {
    if (size == 1)
    return 0;

    int half = size / 2;

// determinare cadran
if (x <= half && y <= half) {
    // cadranul 1: stanga sus
    return get_value(half, x, y);
} else if (x <= half && y > half) {
    // cadranul 2: dreapta sus
    return get_value(half, x, y - half);
} else if (x > half && y <= half) {
    // cadranul 3: stanga jos
    return get_value(half, x - half, y);
} else {
    // cadranul 4: dreapta jos - negare
    return 1 - get_value(half, x - half, y - half);
}
}

int main() {
    ifstream fin("walsh.in");
    ofstream fout("walsh.out");

    int N, K;
    fin >> N >> K;

    for (int i = 0; i < K; ++i) {
        int x, y;
        fin >> x >> y;
        fout << get_value(N, x, y) << "\n";
    }

    return 0;
}
