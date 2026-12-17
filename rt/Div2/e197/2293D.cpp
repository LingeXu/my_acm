#include <bits/stdc++.h>
using namespace std;
#define int long long
const int MOD = 998244353;
int t, n;
vector<int> fac(300005, 1);
void solve() {
    cin >> n;
    map<int, int> mp;
    for(int i = 0; i < n; i++) {
        int x;
        cin >> x;
        mp[x]++;
    }
    int s = 0;
    for(auto &[val, c] : mp) 
        s = (s + c * (n - c + 1)) % MOD;
    int ans = fac[n - 1] * s % MOD;
    cout << ans << '\n';
}
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    for(int i = 1; i < (int)fac.size(); i++)
        fac[i] = fac[i-1] * i % MOD;
    cin >> t;
    while(t--)  solve();
    return 0;
}