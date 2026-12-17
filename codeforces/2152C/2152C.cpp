#include <bits/stdc++.h>
using namespace std;
int t, n, q;
void solve() {
    cin >> n >> q;
    vector<int> a(n), P0(n + 1), P1(n + 1);
    for(int i = 0; i < n; i++) {
        cin >> a[i];
        P0[i + 1] = P0[i] + (a[i] == 0);
        P1[i + 1] = P1[i] + (a[i] == 1);
    }
    vector<int> nxt(n, n - 1);
    for(int i = n - 2; i >= 0; i--) {
        if(a[i] != a[i + 1])    nxt[i] = nxt[i + 1];
        else    nxt[i] = i;
    }
    for(int i = 0; i < q; i++) {
        int l, r;
        cin >> l >> r;
        int cnt0 = P0[r] - P0[l - 1], cnt1 = P1[r] - P1[l - 1];
        if(cnt0 % 3 != 0 || cnt1 % 3 != 0) {
            cout << -1 << '\n';
            continue;
        }
        int ans = (r - l + 1) / 3;
        if(nxt[l - 1] >= r - 1) ans++;
        cout << ans << '\n';
    }
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> t;
    while(t--)  solve();
    return 0;
}