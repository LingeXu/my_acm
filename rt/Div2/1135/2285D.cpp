#include <bits/stdc++.h>
using namespace std;
#define int long long
const int MOD = 1e9 + 7;
#define N 200005
int t, n, m, q;
int fac[N];
void init() {
    fac[0] = 1;
    for(int i = 1; i <= 2e5; i++)
        fac[i] = fac[i - 1] * i % MOD;
}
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
int C(int n, int m) {
    if(m < 0 || m > n) return 0; 
    return fac[n] * inv(fac[m]) % MOD * inv(fac[n - m]) % MOD;
}
void solve() {
    cin >> n >> m >> q;
    vector<int> a(n + 1), pref_sum(n + 1), suff_sum(n + 2);
    for(int i = 1; i <= n; i++) {
        cin >> a[i];
        pref_sum[i] = pref_sum[i - 1] + a[i];
    }
    for(int i = n; i >= 1; i--) 
        suff_sum[i] = suff_sum[i + 1] + a[i];
    vector<int> pos;
    map<int, vector<int>> mp;
    for(int i = 1; i < n; i++) {
        int diff = pref_sum[i] - suff_sum[n + 1 - i];
        if(diff == 0)
            pos.push_back(i);
        else    mp[diff].push_back(i);
    }
    while(q--) {
        int i, v;
        cin >> i >> v;
        if((n % 2 == 1 && i == n / 2 + 1) || v == 0) {
            cout << C((int)pos.size(), m - 1) << '\n';
            continue;
        }
        if(i > (n + 1) / 2) {
            v *= -1;
            i = n + 1 - i;
        }
        int pos1 = lower_bound(pos.begin(), pos.end(), i) - pos.begin() - 1;
        int ans = 2 * (pos1 + 1);
        if(!mp.count(-v)) {
            cout << C(ans, m - 1) << '\n';
            continue;
        }
        int pos2 = lower_bound(mp[-v].begin(), mp[-v].end(), i) - mp[-v].begin();
        int pos3 = lower_bound(mp[-v].begin(), mp[-v].end(), n + 1 - i) - mp[-v].begin() - 1;
        int cnt = ans + pos3 - pos2 + 1;

        //cout << "cnt = " << cnt << '\n';

        cout << C(cnt, m - 1) << '\n';
    }
    return;
}
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    init();
    cin >> t;
    while(t--)  solve();
    return 0;
}