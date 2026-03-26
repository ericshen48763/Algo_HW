#include <iostream>
#include <vector>
#include <queue>
#include <limits>
using namespace std;
struct Edge {
    int to;
    float weight;
    Edge(int t, float w) : to(t), weight(w) {}
};
const double INF = numeric_limits<float>::max();
vector<float> dijkstra(int source, const vector<vector<Edge>>& graph, vector<int>& parent) {
    int n = graph.size() - 1;
    vector<float> distance(n + 1, INF);
    priority_queue<pair<float, int>, vector<pair<float, int>>, greater<pair<float, int>>> pq;
    distance[source] = 0;
    parent[source] = 0;
    pq.push({0, source});
    while (!pq.empty()) {
        auto [current_distance, current_node] = pq.top();
        pq.pop();
        if (current_distance > distance[current_node]) {
            continue;
        }
        for (const auto& edge : graph[current_node]) {
            int next_node = edge.to;
            float new_distance = current_distance + edge.weight;
            if (new_distance < distance[next_node]) {
                distance[next_node] = new_distance;
                parent[next_node] = current_node;
                pq.push({new_distance, next_node});
            }
        }
    }
    return distance;
}
int main() {
    int n, m;
    cin >> n >> m;
    vector<vector<Edge>> graph(n + 1);
    for (int i = 0; i < m; i++) {
        int from, to;
        float weight;
        cin >> from >> to >> weight;
        graph[from].push_back(Edge(to, weight));
    }
    int source;
    cin >> source;
    vector<int> parent(n + 1, -1);
    vector<float> distance = dijkstra(source, graph, parent);
    if (distance[1] == INF) {
        cout << "INF";
    } else {
        cout << distance[1];
    }
    for (int i = 2; i <= n; i++) {
        if (distance[i] == INF) {
            cout << " " << "INF";
        } else {
            cout << " " << distance[i];
        }
    }
    cout << endl;
    cout << parent[1];
    for (int i = 2; i <= n; i++) {
        cout << " " << parent[i];
    }
    cout << endl;
    return 0;
}
