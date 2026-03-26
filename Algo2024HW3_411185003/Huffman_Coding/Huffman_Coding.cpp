#include <iostream>
#include <queue>
#include <vector>
#include <string>
#include <algorithm>
#include <unordered_map>
using namespace std;
struct Node {
    int freq;
    int index;
    Node* left;
    Node* right;
    Node(int freq, int index = -1) : freq(freq), index(index), left(nullptr), right(nullptr) {}
};
struct Compare {
    bool operator()(Node* a, Node* b) {
        return a->freq > b->freq;
    }
};
void generateCodes(Node* root, vector<string>& codes, string currentCode) {
    if (!root) return;
    if (root->index != -1) {
        codes[root->index] = currentCode;
    }
    generateCodes(root->left, codes, currentCode + "0");
    generateCodes(root->right, codes, currentCode + "1");
}
void huffmanCoding(int n, vector<int>& frequencies) {
    priority_queue<Node*, vector<Node*>, Compare> minHeap;
    for (int i = 0; i < n; ++i) {
        minHeap.push(new Node(frequencies[i], i));
    }
    while (minHeap.size() > 1) {
        Node* left = minHeap.top(); minHeap.pop();
        Node* right = minHeap.top(); minHeap.pop();
        Node* merged = new Node(left->freq + right->freq);
        merged->left = left;
        merged->right = right;
        minHeap.push(merged);
    }
    Node* root = minHeap.top();
    vector<string> codes(n);
    generateCodes(root, codes, "");
    cout << n << endl;
    for (int i = 0; i < n; ++i) {
        cout << codes[i];
        if (i != n - 1) cout << " ";
    }
    cout << endl;
}
int main() {
    int n;
    cin >> n;
    vector<int> frequencies(n);
    for (int i = 0; i < n; ++i) {
        cin >> frequencies[i];
    }
    huffmanCoding(n, frequencies);
    return 0;
}
