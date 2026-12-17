#include <bits/stdc++.h>
using namespace std;
#define int long long
const int INF = 1e9;
int t, n;
struct inf {
    int x, y, cnt;
};
void solve() {
    cin >> n;
    vector< pair<int, int> > rec(n);
    int mx = -1, my = -1;
    for(auto &[x, y] : rec) {
        cin >> x >> y;
        mx = max(mx, x);
        my = max(my, y);
    }
    vector< vector<int> > cnt(mx + 1, vector<int>(my + 1)), dp(mx + 1, vector<int>(my + 1));
    for(auto &[x, y] : rec)
        cnt[x][y]++;
    int ans = -1;
    for(int i = 1; i <= mx; i++) {
        for(int j = 1; j <= my; j++) {
            if(i - 1 >= 0)  dp[i][j] = max(dp[i][j], cnt[i][j] + dp[i - 1][j]);
            if(j - 1 >= 0)  dp[i][j] = max(dp[i][j], cnt[i][j] + dp[i][j - 1]);
            ans = max(ans, dp[i][j]);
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