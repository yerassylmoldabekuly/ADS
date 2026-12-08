#include <iostream>
#include <vector>
using namespace std;

vector<int> parent, sz;
int find(int x) {
    if(parent[x] == x) return x;
    return parent[x] = find(parent[x]);
}
bool unite(int a, int b) {
    a = find(a); b = find(b);
    if(a == b) return false;
    if(sz[a] < sz[b]) swap(a, b);
    parent[b] = a;
    sz[a] += sz[b];
    return true;
}
int main() {
    int n, m; cin >> n >> m;
    vector<vector<int>> adj(n+1);
    for(int i = 0; i < m; i++) {
        int u, v; cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    parent.resize(n+1);
    sz.assign(n+1, 1);
    for(int i = 1; i <= n; i++) parent[i] = i;
    vector<bool> active(n+1, false);
    vector<int> ans(n+1);
    int cnt = 0;
    for(int i = n; i >= 1; i--) {
        active[i] = true;
        cnt++;
        for(int v : adj[i])
            if(active[v])
                if(unite(i, v)) cnt--;
        ans[i-1] = cnt;
    }
    for(int i = 1; i <= n; i++) cout << ans[i] << '\n';
}