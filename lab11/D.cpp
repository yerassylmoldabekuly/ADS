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
    int n; cin >> n;
    parent.resize(n+1);
    for(int i = 1; i <= n; i++) parent[i] = i;
    vector<edge> edges;
    for(int i = 1; i <= n; i++) {
        for(int j = 1; j <= n; j++) {
            long long w; cin >> w;
            if(j > i) {
                if(w == 0) unite(i, j);
                else edges.push_back({i, j, w});
            }
        }
    }
    sort(edges.begin(), edges.end(), [](edge a, edge b){return a.cost < b.cost;});
    long long ans = 0;
    for(auto e : edges)
        if(unite(e.u, e.v)) ans += e.cost;
    cout << ans;
}