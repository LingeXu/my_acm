#include <bits/stdc++.h>
using namespace std;
int t, n, q;
void solve() {
    cin >> n >> q;
    vector<int> a(n);
    for(int &x : a)
        cin >> x;
    if(is_sorted(a.begin(), a.end())) {
        cout << 0 << '\n';
        return;
    }
    vector<int> order(n);
    iota(order.begin(), order.end(), 0);
    auto cmp = [&](int &x, int &y) {
        return (a[x] < a[y]) ||(a[x] == a[y] && x < y);
    };
    sort(order.begin(), order.end(), cmp);
    int S = 2;
    while(true) {
        bool ok = true;
        for(int i = 0; i < n; i++) {
            if(i / S != order[i] / S) {
                ok = false;
                break;
            }
        }
        if(ok) {
            cout << S / 2 << '\n';
            return;
        }
        S *= 2;
    }
    return;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> t;
    while(t--)  solve();
    return 0;
}