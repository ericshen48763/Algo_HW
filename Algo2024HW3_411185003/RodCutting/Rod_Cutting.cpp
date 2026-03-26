#include <iostream>
#include <vector>
using namespace std;
int main(){
    int k;
    cin >> k;
    vector<int> p(k + 1);
    vector<int> r(k + 1, 0);
    vector<int> c(k + 1, 0);
    vector<int> cut;
    for (int i = 0; i < k; i++){
        cin >> p[i + 1];
    }
    r[0] = 0;
    for (int i = 1; i <= k; i++){
        int s = INT_MIN;
        for (int j = 1; j <= i; j++){
            if (s < p[j] + r[i - j]){
                s = p[j] + r[i - j];
                c[i] = j;
            }
        }
        r[i] = s;
    }
    int a = k;
    while (a){
        cut.push_back(c[a]);
        a -= c[a];
    }
    cout << r[k];
    cout << '\n'
         << cut.size() << '\n'
         << k << "=";
    for (int i = 0; i < cut.size(); i++){
        cout << cut[i];
        if (i < cut.size() - 1){
            cout << "+";
        }
    }
}