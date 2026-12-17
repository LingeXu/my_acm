#include <bits/stdc++.h>
using namespace std;
#define int long long 
const int MOD = 998244353;
int t, n, m;
void solve() {
    cin >> n >> m;
    vector<int> need(n), dp(n);
    for(int i = 1; i <= m; i++) {
        int l, r;
        cin >> l >> r;
        need[r - 1] = max(need[r - 1], l);
    }
    int ptr = 0, total = 1, bound = 0;
    dp[0] = 1;
    for(int i = 1; i < n; i++) {
        dp[i] = total;
        total = (total + dp[i]) % MOD;
        bound = max(bound, need[i]);
        while(ptr < bound) {
            total = ((total - dp[ptr]) % MOD + MOD) % MOD;
            dp[ptr] = 0;
            ptr++;
        }
    }
    cout << 2 * total % MOD << '\n';
    return;
}
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> t;
    while(t--)  solve();
    return 0;
}