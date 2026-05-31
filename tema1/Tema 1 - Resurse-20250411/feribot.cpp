#include <iostream>
#include <fstream>
#include <algorithm>
#include <vector>

using namespace std;


// functie care determina nr ul de grupuri ce pot fi facute, suma fiecarui grup
// neavand voie sa treaca de maxWeight
int groupingCount(const vector<long long>weights, long long maxWeight) {
    int groups = 1;
    long long currentSum = 0;

    for (int i = 0; i < weights.size(); i++) {
        if (weights[i] > maxWeight) {
            return weights.size() + 1;
        }
        if (currentSum + weights[i] <= maxWeight) {
            currentSum += weights[i];
        } else {
            currentSum = weights[i];
            groups++;
        }
    }
    return groups;
}

int main() {
    ifstream fin("feribot.in");
    ofstream fout("feribot.out");

    int N, K;
    fin >> N >> K;

    long long right = 0;
    long long left = 0;
    vector<long long> weights(N);
    for (int i = 0; i < N; ++i) {
        fin >> weights[i];
        // suma tuturor greutatilor
        right += weights[i];
        if (left < weights[i]) {
            // determin maximul greutatilor
            left = weights[i];
        }
    }
    long long ret = right;

    while (left <= right) {
        long long mid = left + (right - left)/2;
        // folosind cautarea binara, caut cat mai eficient un maxim
        // dupa care sa pot grupa masinile folosind cel mai mic maxim posibil
        int groups = groupingCount(weights, mid);
        // daca pot forma mai putin de K grupuri, caut maximul optim in stanga
        if (groups <= K) {
            ret = mid;
            right = mid - 1;
        } else {
            // altfel, ma uit in partea dreapta a intervalului
            left = mid + 1;
        }
    }

    fout <<ret<< "\n";

    return 0;
}
