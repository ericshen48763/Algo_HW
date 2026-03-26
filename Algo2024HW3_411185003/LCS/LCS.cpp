#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;
pair<int, vector<string>> lcs(const vector<string>& x, const vector<string>& y) {
    int m = x.size();
    int n = y.size();
    vector<vector<int>> C(m + 1, vector<int>(n + 1, 0));
    for (int i = 1; i <= m; ++i) {
        for (int j = 1; j <= n; ++j) {
            if (x[i - 1] == y[j - 1]) {
                C[i][j] = C[i - 1][j - 1] + 1;
            } else {
                C[i][j] = max(C[i - 1][j], C[i][j - 1]);
            }
        }
    }
    vector<string> LCS;
    int i = m, j = n;
    while (i > 0 && j > 0) {
        if (x[i - 1] == y[j - 1]) {
            LCS.push_back(x[i - 1]);
            i--;
            j--;
        } else if (C[i - 1][j] >= C[i][j - 1]) {
            i--;
        } else {
            j--;
        }
    }
    reverse(LCS.begin(),LCS.end());
    return {LCS.size(), LCS};
}

int main() {
    string alphabet;
    getline(cin, alphabet);
    int m, n;
    cin >> m >> n;
    vector<string> x(m);
    vector<string> y(n);
    for (int i = 0; i < m; ++i) cin >> x[i];
    for (int i = 0; i < n; ++i) cin >> y[i];
    auto [L, lcsSequence] = lcs(x, y);
    cout << L << endl;
    for (size_t i = 0; i < lcsSequence.size(); ++i) {
        cout << lcsSequence[i];
        if (i != lcsSequence.size() - 1) cout << " ";
    }
    cout << endl;
    return 0;
}
