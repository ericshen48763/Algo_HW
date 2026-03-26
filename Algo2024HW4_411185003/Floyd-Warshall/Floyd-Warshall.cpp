#include <iostream>
#include <vector>
#include <iomanip>
#include <limits>
using namespace std;
const double INF = numeric_limits<double>::infinity();
void floydWarshall(int n, vector<vector<double>>& dist) {
    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= n; ++j) {
            for (int k = 1; k <= n; ++k) {
                if (dist[j][i] < INF && dist[i][k] < INF) {
                    dist[j][k] = min(dist[j][k], dist[j][i] + dist[i][k]);
                }
            }
        }
    }
}

int main() {
    int n, m;
    cin >> n >> m;
    vector<vector<double>> dist(n + 1, vector<double>(n + 1, INF));
    for (int i = 1; i <= n; ++i) dist[i][i] = 0;
    for (int i = 0; i < m; ++i) {
        int u, v;
        double w;
        cin >> u >> v >> w;
        dist[u][v] = w;
    }
    floydWarshall(n, dist);
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            if (dist[i][j] == INF) {
                cout << "N";
            } else {
                cout << dist[i][j];
            }
            if(j < n) cout << " ";
        }
        cout << endl;
    }
    return 0;
}
