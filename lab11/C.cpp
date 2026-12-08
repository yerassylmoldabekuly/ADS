#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct edge {int u, v; long long cost;};
vector<int> parent;
int find(int x) {
    if(parent[x] == x) return x;
    return parent[x] = find(parent[x]);
}
bool unite(int a, int b) {
    a = find(a); b = find(b);
    if(a == b) return false;
    parent[b] = a;
    return true;
}
int main() {
    int n, m; cin >> n >> m;
    long long A, B; cin >> A >> B;
    vector<edge> edges;
    for(int i = 0; i < m; i++) {
        string type;
        int u, v;
        long long w;
        cin >> type >> u >> v >> w;
        long long cost;
        if(type == "big") cost = w * A;
        else if(type == "small") cost = w * B;
        else cost = w * min(A, B);
        edges.push_back({u, v, cost});
    }
    sort(edges.begin(), edges.end(), [](edge a, edge b){return a.cost < b.cost;});
    parent.resize(n+1);
    for(int i = 1; i <= n; i++) parent[i] = i;
    long long ans = 0; int cnt = 0;
    for(auto e : edges) {
        if(unite(e.u, e.v)) {
            ans += e.cost;
            cnt++;
            if(cnt == n-1) break;
        }
    }
    cout << ans;
}