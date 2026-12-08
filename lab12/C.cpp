#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
using namespace std;

int bfs(vector<vector<int>>& g, int n) {
    vector<int> d(n, -1);
    queue<int> q;
    d[0] = 0;
    q.push(0);
    while(!q.empty()) {
        int v = q.front(); q.pop();
        for(int u : g[v]) {
            if(d[u] == -1) {
                d[u] = d[v] + 1;
                q.push(u);
            }
        }
    }
    return d[n-1];
}
int main() {
    int n, m; cin >> n >> m;
    vector<vector<int>> rail(n), road(n);
    vector<vector<bool>> has(n, vector<bool>(n, false));
    for(int i = 0; i < m; i++) {
        int u, v; cin >> u >> v;
        u--; v--;
        rail[u].push_back(v);
        rail[v].push_back(u);
        has[u][v] = has[v][u] = true;
    }
    for(int i = 0; i < n; i++)
        for(int j = 0; j < n; j++)
            if(i != j && !has[i][j])
                road[i].push_back(j);
    int a = bfs(rail, n), b = bfs(road, n);
    if(a == -1 || b == -1) cout << -1;
    else cout << max(a, b);
}