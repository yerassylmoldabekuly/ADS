#include <iostream>
#include <vector>
#include <string>
using namespace std;

vector<int> prefixFunction(const string& s) {
    int n = s.size();
    vector<int> pi(n, 0);
    for (int i = 1; i < n; i++) {
        int j = pi[i - 1];
        while (j > 0 && s[i] != s[j]) {
            j = pi[j - 1];
        }
        if (s[i] == s[j]) {
            j++;
        }
        pi[i] = j;
    }
    return pi;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string text, pattern;
    cin >> text >> pattern;
    vector<int> pi = prefixFunction(pattern);
    vector<int> positions;
    int j = 0;
    int m = pattern.size();
    for (int i = 0; i < (int)text.size(); i++) {
        while (j > 0 && text[i] != pattern[j]) {
            j = pi[j - 1];
        }
        if (text[i] == pattern[j]) {
            j++;
        }
        if (j == m) {
            positions.push_back(i - m + 2);
            j = pi[j - 1];
        }
    }
    cout << positions.size() << '\n';
    for (int pos : positions) {
        cout << pos << " ";
    }
    cout << '\n';
    return 0;
}