#include <bits/stdc++.h>
using namespace std;
#define int long long
const int MOD = 998244353;
int t, n, q;
int quick_pow(int a, int p) {
    int base = a % MOD, res = 1;
    while(p) {
        if(p & 1)   res = res * base % MOD;
        p >>= 1;
        base = base * base % MOD;
    }
    return res;
}
int inv(int x) {
    return quick_pow(x, MOD - 2);
}
void solve() {
    cin >> n >> q;
    vector<int> a(n + 1), b(n + 1), c(n + 1), d(n + 1), o(q), x(q);
    for(int i = 1; i <= n; i++) {
        cin >> a[i];
        c[i] = a[i];
    }
    for(int i = 1; i <= n; i++) {
        cin >> b[i];
        d[i] = b[i];
    }
    sort(a.begin() + 1, a.end());
    sort(b.begin() + 1, b.end());
    int ans = 1;
    for(int i = 1; i <= n; i++)
        ans = ans * min(a[i], b[i]) % MOD;
    cout << ans << ' ';
    for(int i = 0; i < q; i++)
        cin >> o[i] >> x[i];
    for(int i = 0; i < q; i++) {
        if(o[i] == 1) {
            int v = c[x[i]];
            int pos = upper_bound(a.begin(), a.end(), v) - a.begin() - 1;
            ans = ans * inv(min(a[pos], b[pos])) % MOD;
            a[pos]++;
            ans = ans * min(a[pos], b[pos]) % MOD;
            c[x[i]]++;
        }
        else {
            int v = d[x[i]];
            int pos = upper_bound(b.begin(), b.end(), v) - b.begin() - 1;
            ans = ans * inv(min(a[pos], b[pos])) % MOD;
            b[pos]++;
            ans = ans * min(a[pos], b[pos]) % MOD;
            d[x[i]]++;
        }
        cout << ans << ' ';
    }
    cout << '\n';
    return;
}
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> t;
    while(t--)  solve();
    return 0;
}