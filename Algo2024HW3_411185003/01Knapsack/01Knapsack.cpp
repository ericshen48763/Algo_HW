#include <iostream>
#include <vector>
#include <tuple>
#include <algorithm>
using namespace std;
tuple<int, int, vector<int>> doubleKnapsack(int n, int W, int V, vector<int>& values, vector<int>& weights, vector<int>& volumes) {
    vector<vector<vector<int>>> dp(n + 1, vector<vector<int>>(W + 1, vector<int>(V + 1, 0)));
    vector<vector<vector<vector<int>>>> selectedItems(n + 1, vector<vector<vector<int>>>(W + 1, vector<vector<int>>(V + 1)));
    for (int i = 1; i <= n; ++i) {
        for (int w = 0; w <= W; ++w) {
            for (int v = 0; v <= V; ++v) {
                if (weights[i - 1] <= w && volumes[i - 1] <= v) {
                    if (dp[i - 1][w][v] > dp[i - 1][w - weights[i - 1]][v - volumes[i - 1]] + values[i - 1]) {
                        dp[i][w][v] = dp[i - 1][w][v];
                        selectedItems[i][w][v] = selectedItems[i - 1][w][v];
                    } else {
                        dp[i][w][v] = dp[i - 1][w - weights[i - 1]][v - volumes[i - 1]] + values[i - 1];
                        selectedItems[i][w][v] = selectedItems[i - 1][w - weights[i - 1]][v - volumes[i - 1]];
                        selectedItems[i][w][v].push_back(i);
                    }
                } else {
                    dp[i][w][v] = dp[i - 1][w][v];
                    selectedItems[i][w][v] = selectedItems[i - 1][w][v];
                }
            }
        }
    }
    int maxValue = dp[n][W][V];
    vector<int> items = selectedItems[n][W][V];
    sort(items.begin(), items.end());
    return {maxValue, (int)items.size(), items};
}

int main() {
    int n, W, V;
    cin >> n >> W >> V;
    vector<int> values(n), weights(n), volumes(n);
    for (int i = 0; i < n; ++i) cin >> values[i];
    for (int i = 0; i < n; ++i) cin >> weights[i];
    for (int i = 0; i < n; ++i) cin >> volumes[i];
    auto [maxValue, count, items] = doubleKnapsack(n, W, V, values, weights, volumes);
    cout << maxValue << endl;
    cout << count << endl;
    cout << "(";
    for (size_t i = 0; i < items.size(); ++i) {
        cout << items[i];
        if (i != items.size() - 1) cout << ",";
    }
    cout << ")" << endl;
    return 0;
}
