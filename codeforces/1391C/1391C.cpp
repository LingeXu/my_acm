#include <bits/stdc++.h>
using namespace std;
#define int long long
const int MOD = 1e9 + 7;
vector<int> fac;
void init(int n) {
    fac[0] = 1;
    for(int i = 1; i <= n; i++)
        fac[i] = fac[i - 1] * i % MOD;
}
int qpow(int a, int p) {
    int base = a % MOD, res = 1;
    while(p) {
        if(p & 1)   res = res * base % MOD;
        p >>= 1;
        base = base * base % MOD;
    }
    return res;
}
int n;
void solve() {
    cin >> n;
    cout << ((fac[n] - qpow(2, n - 1)) % MOD + MOD) % MOD << '\n';
    return;
}
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    fac.assign(1000001, 1);
    init(1000000);
    solve();
    return 0;
}