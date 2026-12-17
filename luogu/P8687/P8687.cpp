#include <bits/stdc++.h>
using namespace std;
#define int long long
const int INF = 1e9;
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n, m, k;
    cin >> n >> m >> k;
    const int FULL = 1LL << m;
    vector<int> dp(FULL, INF);
    dp[0] = 0;
    vector<int> bag;
    for(int i = 0; i < n; i++) {
        int mask = 0;
        for(int j = 0; j < k; j++) {
            int x;
            cin >> x;
            mask |= (1LL << (x - 1));
        }
        bag.push_back(mask);
        dp[mask] = 1;
    }
    for(int i = 0; i < FULL; i++) {
        if(dp[i] == INF)    continue;
        for(int j : bag)    dp[i | j] = min(dp[i | j], dp[i] + 1);
    }
    cout << (dp[FULL - 1] == INF ? -1 : dp[FULL - 1]) << '\n';
    return 0;
}