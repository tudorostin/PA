#include <iostream>
#include <fstream>
#include <vector>
#include <queue>
#include <algorithm>
#include <cstring>
#include <stack>
#define MAX 105
using namespace std;

// verific sa nu accesez vreun vecin din afara matricei
bool isValidNeighbor(int nx, int ny, bool visited[][MAX], int N, int M, int K) {
    if (nx >= 0 && nx < N && ny >= 0 && ny < M
                                    && visited[nx][ny] == false) {
                                        return true;
                                    }
    return false;
}

int dfs_modified(int mat[][MAX], int i, int j, int N, int M, int K) {
    // vectorii de directie
    int dRow[] = {-1, 1, 0, 0};
    int dCol[] = {0, 0, -1, 1};

    // initializare stiva si visited
    stack<pair<int, int>> s;
    s.push({i, j});
    bool visited[MAX][MAX] = {false};
    visited[i][j] = true;
    // min si max incep de la elem curent
    int minimum = mat[i][j];
    int maximum = mat[i][j];
    int cnt = 1;
    // dfs
    while (!s.empty()) {
        int x = s.top().first;
        int y = s.top().second;
        s.pop();

        for (int d = 0; d < 4; d++) {
            // coordonatele vecinului
            int nx = x + dRow[d];
            int ny = y + dCol[d];
            // verificare validitate vecin
            if (isValidNeighbor(nx, ny, visited, N, M, K)) {
                // determinarea noului max si min
                int new_min = min(minimum, mat[nx][ny]);
                int new_max = max(maximum, mat[nx][ny]);
                if (new_max - new_min <= K) {
                    // cresc aria cu o unitate
                    cnt++;
                    // pun vecinul in stiva + visit
                    s.push({nx, ny});
                    visited[nx][ny] = true;
                    // actualizez min si max
                    minimum = new_min;
                    maximum = new_max;
                }
            }
        }
    }
    return cnt;
}

int main() {
    ifstream fin("p2.in");
    ofstream fout("p2.out");
    int n, m, k, max = -1;
    fin>>n>>m>>k;
    int mat[MAX][MAX];
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            fin>>mat[i][j];
        }
    }
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            // calculez aria zonei pornind din (i, j)
            // si actualizez daca e mai mare
            if (max < dfs_modified(mat, i, j, n, m, k)) {
                max = dfs_modified(mat, i, j, n, m, k);
            }
        }
    }
    fout<<max<<"\n";
}
