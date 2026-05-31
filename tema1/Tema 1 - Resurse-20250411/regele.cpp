#include <iostream>
#include <vector>
#include <algorithm>
#include <fstream>

using namespace std;

// functie care calculeaza costurile dintre orasele vecine
vector<long long> calculateEdgeCosts(vector<long long> coordonates) {
    vector<long long> edgeCosts(coordonates.size(), 0);
    for (int i = 1; i < coordonates.size() - 1; i++) {
        edgeCosts[i] = coordonates[i + 1] - coordonates[i];
    }
    return edgeCosts;
}

// cautarea binara pentru cel mai mare k astfel incat maxWeights[k] <= maxCost
int findMaxCitiesUnderCost(const vector<long long>& maxCityWeights,
                            long long maxCost, int lo, int hi) {
    if (lo > hi) return hi;

    int mid = (lo + hi) / 2;

    if (maxCityWeights[mid] <= maxCost)
        return findMaxCitiesUnderCost(maxCityWeights, maxCost, mid + 1, hi);
    else
        return findMaxCitiesUnderCost(maxCityWeights, maxCost, lo, mid - 1);
}

// programarea dinamica pentru a calcula costul minim
// necesar pentru a activa k orase
vector<long long> computeMaxWeightCoverage(vector<long long> costs, int N) {
    vector<long long> dp_current0(N + 1, -1), dp_current1(N + 1, -1);
    dp_current0[0] = 0;
    vector<long long> dp_next0(N + 1), dp_next1(N + 1);
    for (int i = 1; i < N; i++) {
    fill(dp_next0.begin(), dp_next0.end(), -1);
    fill(dp_next1.begin(), dp_next1.end(), -1);

    int k = 0;
    while (k <= i) {
        // daca nu activez ruta anterioara
        if (dp_current0[k] != -1) {
            // pastrez starea
            if (dp_next0[k] < dp_current0[k]) {
                dp_next0[k] = dp_current0[k];
            }
            // activez ruta curenta si cresc k
            if (dp_next1[k + 1] < dp_current0[k] + costs[i]) {
                dp_next1[k + 1] = dp_current0[k] + costs[i];
            }
        }
        // daca ruta precedenta a fost activata
        if (dp_current1[k] != -1) {
            long long current1Cost = dp_current1[k] + costs[i];
            // nu activez ruta curenta, dar cumulez costul
            if (dp_next0[k] < current1Cost) {
                dp_next0[k] = current1Cost;
            }
            // activez ruta curenta
            if (dp_next1[k + 1] < current1Cost) {
                dp_next1[k + 1] = current1Cost;
            }
        }
        k++;
    }

    dp_current0 = dp_next0;
    dp_current1 = dp_next1;
}
    vector<long long> maxWeights(N + 1);
        for (int k = 0; k <= N; k++) {
            maxWeights[k] = max(dp_next0[k], dp_next1[k]);
            // asigur monocitatea
            if (maxWeights[k] < maxWeights[k - 1] && k > 0) {
                maxWeights[k] = maxWeights[k - 1];
            }
        }

    return maxWeights;
}



int main() {
    ifstream fin("regele.in");
    ofstream fout("regele.out");

    int N;
    fin >> N;

    vector<long long> coord(N + 1, 0);
    for (int i = 1; i <= N; i++) {
        fin >> coord[i];
    }

    vector<long long> costs = calculateEdgeCosts(coord);

    int Q;
    fin >> Q;
    vector<long long> M(Q);
    for (int i = 0; i < Q; i++) {
        fin >> M[i];
    }

    vector<long long> maxCoveredWeights = computeMaxWeightCoverage(costs, N);

    for (long long i = 0; i < M.size(); i++) {
        int ret = findMaxCitiesUnderCost(maxCoveredWeights, M[i], 0, N);
        fout << ret << '\n';
    }

    return 0;
}
