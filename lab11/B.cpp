#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

long long solve(vector<int>& a) {
    long long sum = 0;
    int mn = a[0];
    for(int x : a) {
        sum += x;
        mn = min(mn, x);
    }
    return sum + (long long)(a.size()-2) * mn;
}
int main() {
    int n; cin >> n;
    vector<int> a(n);
    for(auto& x : a) cin >> x;
    cout << solve(a);
}