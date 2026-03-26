#include <iostream>
#include <vector>
#include <limits>
#include <queue>
#include <tuple>
#include <string>
using namespace std;
const double INF = numeric_limits<double>::infinity();
struct Edge {
    int u, v;
    double weight;
};
bool bellmanFord(int n, int source, vector<Edge>& edges, vector<double>& h) {
    h.assign(n + 1, INF);
    h[source] = 0;
    for (int i = 1; i <= n; ++i) {
        for (const auto& edge : edges) {
            if (h[edge.u] < INF && h[edge.u] + edge.weight < h[edge.v]) {
                h[edge.v] = h[edge.u] + edge.weight;
                if (i == n) return false;
            }
        }
    }
    return true;
}
vector<double> dijkstra(int n, int source, vector<vector<pair<int, double>>>& adj) {
    vector<double> dist(n + 1, INF);
    priority_queue<pair<double, int>, vector<pair<double, int>>, greater<>> pq;
    dist[source] = 0;
    pq.emplace(0, source);
    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();
        if (d > dist[u]) continue;
        for (const auto& [v, weight] : adj[u]) {
            if (dist[u] + weight < dist[v]) {
                dist[v] = dist[u] + weight;
                pq.emplace(dist[v], v);
            }
        }
    }
    return dist;
}
int main() {
    int n, m;
    cin >> n >> m;
    vector<Edge> edges;
    vector<vector<pair<int, double>>> adj(n + 1);
    for (int i = 0; i < m; ++i) {
        int u, v;
        double w;
        cin >> u >> v >> w;
        edges.push_back({u, v, w});
        adj[u].emplace_back(v, w);
    }
    for (int i = 1; i <= n; ++i) {
        edges.push_back({0, i, 0});
    }
    vector<double> h;
    if (!bellmanFord(n, 0, edges, h)) {
        for (int i = 1; i <= n; ++i) {
            cout << "N";
            if(i < n) cout<<" ";
        }
        cout<<'\n';
        return 0;
    }
    vector<vector<pair<int, double>>> newAdj(n + 1);
    for (const auto& edge : edges) {
        if (edge.u != 0) {
            double newWeight = edge.weight + h[edge.u] - h[edge.v];
            newAdj[edge.u].emplace_back(edge.v, newWeight);
        }
    }
    for (int i = 1; i <= n; ++i) {
        if(h[i]==INF){
            cout<<"N";
        }
        else{
            cout<<to_string(static_cast<int>(h[i]));
        }
        if(i < n) cout<<" ";
    }
    cout<<'\n';
    vector<vector<double>> result(n + 1, vector<double>(n + 1, INF));
    for (int i = 1; i <= n; ++i) {
        vector<double> dist = dijkstra(n, i, newAdj);
        for (int j = 1; j <= n; ++j) {
            if (dist[j] == INF) {
                result[i][j] = INF;
            } else {
                result[i][j] = dist[j] - h[i] + h[j];
            }
        }
    }
    cout<<'\n';
    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= n; ++j) {
            if (result[i][j] == INF) {
                cout << "N";
            } else {
                cout << static_cast<int>(result[i][j]);
            }
            if(j < n) cout<<" ";
        }
        cout<<'\n';
    }

    return 0;
}