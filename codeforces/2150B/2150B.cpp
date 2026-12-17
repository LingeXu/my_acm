#include <bits/stdc++.h>
using namespace std;
#define int long long
const int MOD = 998244353;
int t, n;
int fac[200001];
void init() {
    fac[0] = 1;
    for(int i = 1; i <= 200000; i++)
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
    if(m == 0)  return 1;
    if(n == m)  return 1;
    return fac[n] * inv(fac[m]) % MOD * inv(fac[n - m]) % MOD;
}
void solve() {
    cin >> n;
    vector<int> a(n);
    int sum = 0;
    for(int &x : a) {
        cin >> x;
        sum += x;
    }
    if(sum != n) {
        cout << 0 << '\n';
        return;
    }
    for(int i = (n + 1) / 2 + 1; i <= n; i++) {
        if(a[i - 1] != 0) {
            cout << 0 << '\n';
            return;
        }
    }
    vector < pair<int, int> > rem;
    if(n % 2 == 1)  rem.push_back(make_pair(n / 2 + 1, 1));
    for(int i = n / 2; i > 0; i--)
        rem.push_back(make_pair(i, 2));
    int ans = 1;
    int sf = 0;
    for(int i = 0; i < (int)rem.size(); i++) {
        int cur = rem[i].first;
        int need = a[cur - 1];
        if(need > rem[i].second + sf) {
            cout << 0 << '\n';
            return;
        }
        ans = ans * C(rem[i].second + sf, need) % MOD;
        sf = rem[i].second + sf - need;
    }  
    cout << ans << '\n';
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