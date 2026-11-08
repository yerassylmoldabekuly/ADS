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

    string s, T;
    int K;

    cin >> s >> K;
    cin >> T;

    vector<int> pi = prefixFunction(s);

    int j = 0;
    int count = 0;

    for (char c : T) {

        while (j > 0 && c != s[j]) {
            j = pi[j - 1];
        }

        if (c == s[j]) {
            j++;
        }

        if (j == (int)s.size()) {
            count++;

            if (count >= K) {
                cout << "YES\n";
                return 0;
            }

            j = pi[j - 1];
        }
    }

    cout << "NO\n";

    return 0;
}