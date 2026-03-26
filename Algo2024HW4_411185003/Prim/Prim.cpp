#include <iostream>
#include <vector>
#include <queue>
#include <limits>
using namespace std;
typedef pair<double, int> Edge;
void primMST(int n, int m, vector<vector<pair<int, double>>>& adjList, int start) {
    vector<int> parent(n + 1, -1);
    vector<double> key(n + 1, numeric_limits<double>::max());
    vector<bool> inMST(n + 1, false);
    double totalWeight = 0.0;
    priority_queue<Edge, vector<Edge>, greater<Edge>> pq;
    pq.push({0.0, start});
    key[start] = 0.0;
    parent[start] = 0;
    while (!pq.empty()) {
        int u = pq.top().second;
        double weight = pq.top().first;
        pq.pop();
        if (inMST[u]) continue;
        inMST[u] = true;
        totalWeight += weight;
        for (auto& neighbor : adjList[u]) {
            int v = neighbor.first;
            double w = neighbor.second;
            if (!inMST[v] && key[v] > w) {
                key[v] = w;
                pq.push({w, v});
                parent[v] = u;
            }
        }
    }
    for (int i = 1; i <= n; ++i) {
        cout << parent[i];
        if(i < n) cout<<" "; 
    }
    cout << endl;
    cout << (int)totalWeight << endl;
}
int main() {
    int n, m;
    cin >> n >> m;
    vector<vector<pair<int, double>>> adjList(n + 1);
    for (int i = 0; i < m; ++i) {
        int u, v;
        double w;
        cin >> u >> v >> w;
        adjList[u].push_back({v, w});
        adjList[v].push_back({u, w});
    }
    int start;
    cin >> start;
    primMST(n, m, adjList, start);
    return 0;
}
