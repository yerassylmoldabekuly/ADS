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

    string s1, s2;
    cin >> s1 >> s2;

    int n = s1.size();

    string doubled = s2 + s2;

    vector<int> pi = prefixFunction(s1);

    int j = 0;

    for (int i = 0; i < 2 * n - 1; i++) {

        while (j > 0 && doubled[i] != s1[j]) {
            j = pi[j - 1];
        }

        if (doubled[i] == s1[j]) {
            j++;
        }

        if (j == n) {
            int pos = i - n + 1;
            cout << pos << '\n';
            return 0;
        }
    }

    cout << -1 << '\n';

    return 0;
}