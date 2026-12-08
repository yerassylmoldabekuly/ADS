#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct segment { int l, r, c; };
vector<int> parent;
int findnext(int x) {
    if(parent[x] == x) return x;
    return parent[x] = findnext(parent[x]);
}
int main() {
    int n, m; cin >> n >> m;
    vector<segment> a(m);
    for(int i = 0; i < m; i++) cin >> a[i].l >> a[i].r >> a[i].c;
    sort(a.begin(), a.end(), [](segment x, segment y) {return x.c < y.c;});
    parent.resize(n+1);
    for(int i = 1; i <= n; i++) parent[i] = i;
    long long ans = 0;
    for(auto s : a) {
        int i = findnext(s.l);
        while(i < s.r) {
            ans += s.c;
            parent[i] = findnext(i+1);
            i = findnext(i);
        }
    }
    cout << ans;
}