#include <iostream>
#include <fstream>
#include <vector>
#include <queue>
#include <algorithm>

using namespace std;


// construiesc muchiile grafului
vector<pair<int, int>> edgesBuild(vector<int> v, vector<vector<int>> levels) {
    vector<pair<int, int>> edges;
    int maxLevel = *max_element(v.begin(), v.end());

    for (int i = 0; i < maxLevel; i++) {
        // daca nu exista pe acel nivel nimic
        // sau am mai multe radacini nu e ok
        if (levels[i].empty() || levels[0].size() > 1) {
            return {};
        }

        for (int node : levels[i + 1]) {
            int parent = levels[i][0];
            edges.push_back({parent, node});
        }
    }
    return edges;
}


int main() {
    ifstream fin("p1.in");
    ofstream fout("p1.out");

    int N;
    fin >> N;

    vector<int> v(N + 1);
    for (int i = 1; i <= N; i++) {
        fin >> v[i];
    }

    vector<vector<int>> levels(N + 1);
    for (int i = 1; i <= N; i++) {
        levels[v[i]].push_back(i);
    }

    vector<pair<int, int>> edges = edgesBuild(v, levels);

    if (edges.empty()) {
        fout << -1 << "\n";
        return 0;
    } else {
        fout << edges.size() << "\n";
        for (pair<int, int> edge : edges) {
            fout << edge.first << " " << edge.second << "\n";
        }
    }

    return 0;
}
