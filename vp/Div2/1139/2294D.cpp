#include <bits/stdc++.h>
using namespace std;
const int INF = 1e9;
int t, n;
void solve() {
    cin >> n;
    vector<int> a(n);
    int u = 0;
    vector<int> cnt(128);
    for(int &x : a) {
        cin >> x;
        cnt[x]++;
        u |= x;
    }
    vector<int> dp(128, INF);
    dp[0] = 0;
    for(int v = 0; v < 128; v++) {
        if(cnt[v] == 0) continue;
        for(int mask = 0; mask < 128; mask++) {
            if(dp[mask] == INF) continue;
            int nm = mask | v;
            dp[nm] = min(dp[nm], dp[mask] + 1);
        }
    }
    int ans = 0;
    for(int i = 6; i >= 0; i--) {
        int cur = 0, pre = 0;
        for(int j = 0; j < 128; j++) {
            if(((j >> i) & 1) && (cnt[j] > 0)) {
                cur += cnt[j];
                pre |= j;
            }
        }
        if(cur == 0)    continue;
        for(int j = 0; j < 128; j++) {
            if((j >> i) & 1)    continue;
            if(dp[j] == INF)    continue;
            if(((pre | j) >> (i + 1)) == (u >> (i + 1)))    
                ans = max(ans, n - (cur + dp[j]));
        }
    }
    cout << ans << '\n';
    return;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> t;
    while(t--)  solve();
    return 0;
}