#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>
using namespace std;

int main() {
    int n; cin >> n;
    vector<pair<long long, long long>> p(n);
    for(int i = 0; i < n; i++)
        cin >> p[i].first >> p[i].second;
    vector<long long> d(n, 1e18);
    vector<bool> used(n, false);
    d[0] = 0;
    for(int i = 0; i < n; i++) {
        int v = -1;
        for(int j = 0; j < n; j++)
            if(!used[j] && (v == -1 || d[j] < d[v])) v = j;
        if(v == n - 1) break;
        used[v] = true;
        for(int u = 0; u < n; u++) {
            long long dx = p[v].first - p[u].first;
            long long dy = p[v].second - p[u].second;
            long long w = abs(dx) + abs(dy);
            d[u] = min(d[u], max(d[v], w));
        }
    }
    cout << d[n-1];
}