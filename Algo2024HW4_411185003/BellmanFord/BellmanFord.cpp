#include <iostream>
#include <vector>
#include <limits>
using namespace std;
const double INF = numeric_limits<double>::max();
struct Edge {
    int u, v;
    double weight;
};
void bellmanFord(int n, int m, vector<Edge>& edges, int start) {
    vector<double> distance(n + 1, INF);
    vector<int> parent(n + 1, -1);
    distance[start] = 0.0;
    parent[start] = 0;
    for (int i = 1; i < n; ++i) {
        for (auto& edge : edges) {
            int u = edge.u, v = edge.v;
            double weight = edge.weight;
            if (distance[u] != INF && distance[u] + weight < distance[v]) {
                distance[v] = distance[u] + weight;
                parent[v] = u;
            }
        }
    }
    for (auto& edge : edges) {
        int u = edge.u, v = edge.v;
        double weight = edge.weight;
        if (distance[u] != INF && distance[u] + weight < distance[v]) {
            cout << "There is a negative weight cycle in the graph" << endl;
            return;
        }
    }
    for (int i = 1; i <= n; ++i) {
        if (distance[i] == INF) {
            cout << "INF";
        } else {
            cout << distance[i];
        }
        if(i < n) cout<<" ";
    }
    cout << endl;
    for (int i = 1; i <= n; ++i) {
        cout << parent[i] << " ";
    }
    cout << endl;
}
int main() {
    int n, m;
    cin >> n >> m;
    vector<Edge> edges;
    for (int i = 0; i < m; ++i) {
        int u, v;
        double w;
        cin >> u >> v >> w;
        edges.push_back({u, v, w});
    }
    int start;
    cin >> start;
    bellmanFord(n, m, edges, start);
    return 0;
}
