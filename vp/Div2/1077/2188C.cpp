#include <bits/stdc++.h>
using namespace std;
#define int long long
int t, n;
void solve() {
    cin >> n;
    vector<int> a(n), b(n);
    int mx = -1, mn = 1e9 + 1;
    for(int i = 0; i < n; i++) {
        cin >> a[i];
        b[i] = a[i];
        mx = max(mx, a[i]);
        mn = min(mn, a[i]);
    }
    sort(b.begin(), b.end());
    bool ok = true;
    for(int i = 0; i < n; i++) {
        if(a[i] != b[i]) {
            ok = false;
            break;
        }
    }
    if(ok) {
        cout << -1 << '\n';
        return;
    }
    int k = 1e9;
    for(int i = 0; i < n; i++) {
        if(a[i] != b[i]) {
            k = min(k, max(mx - a[i], a[i] - mn));
        }
    }
    cout << k << '\n';
    return;
}
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> t;
    while(t--)  solve();
    return 0;
}