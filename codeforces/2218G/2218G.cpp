#include <bits/stdc++.h>
using namespace std;
#define int long long
const int MOD = 676767677;
int t, n, m;
int qpow(int a, int p) {
    int base = a % MOD, res = 1;
    while(p) {
        if(p & 1)   res = res * base % MOD;
        p >>= 1;
        base = base * base % MOD;
    }
    return res;
}
void solve() {
    cin >> n >> m;
    vector<int> a(n), cnt(m), P(m);
    map< int, vector<int> > mp;
    int mx = 0;
    for(int i = 0; i < n; i++) {
        cin >> a[i];
        mx = max(mx, a[i]);
        cnt[a[i]]++;
        mp[a[i]].push_back(i);
    }
    for(int i = 0; i < n; i++) {
        if(i == 0 && a[i + 1] >= a[i] && a[i] != 0) {
            cout << 0 << '\n';
            return;
        }
        if(i == n - 1 && a[i - 1] >= a[i] && a[i] != 0) {
            cout << 0 << '\n';
            return;
        }
        if(a[i - 1] >= a[i] && a[i] <= a[i + 1] && a[i] != 0) {
            cout << 0 << '\n';
            return;
        }
    }
    for(int i = 0; i <= mx; i++) {
        if(i == 0)  P[i] = cnt[i];
        else    P[i] = P[i - 1] + cnt[i];
    }
    int ans = 1;
    for(int i = mx; i >= 1; i--) {
        if(i == 1) {
            ans = ans * qpow(cnt[0], cnt[1]) % MOD;
            continue;
        }
        vector<int> vec = mp[i];
        for(int idx : vec) {
            int L = 1, R = P[i - 1];
            if(idx - 1 >= 0 && a[idx - 1] < i - 1)   L = max(L, P[a[idx] - 2] + 1);
            if(idx + 1 < n && a[idx + 1] < i - 1)   L = max(L, P[a[idx] - 2] + 1);
            ans = ans * (R - L + 1) % MOD;
            //cout << "idx = " << idx << ", ans = " << ans << '\n';
        }
    }
    cout << ans << '\n';
    return;
}
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> t;
    while(t--)  solve();
    return 0;
}