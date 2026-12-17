#include <bits/stdc++.h>
using namespace std;
int t, n;
string s1, s2;
void solve() {
    cin >> n >> s1 >> s2;
    vector<int> dp(n + 1);
    dp[0] = 0;
    if(s1[0] == s2[0])
        dp[1] = 0;
    else    dp[1] = 1;
    for(int i = 2; i <= n; i++) {
        dp[i] = 2 * i;
        if(s1[i - 1] == s2[i - 1]) {
            dp[i] = min(dp[i], dp[i - 1]);
        }
        else {
            dp[i] = min(dp[i], dp[i - 1] + 1);
        }
        if(s1[i - 1] == s1[i - 2] && s2[i - 1] == s2[i - 2]) {
            dp[i] = min(dp[i], dp[i - 2]);
        }
        else {
            dp[i] = min(dp[i], dp[i - 2] + (s1[i - 1] != s1[i - 2]) + (s2[i - 1] != s2[i - 2]));
        }
    }
    cout << dp[n] << '\n';
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> t;
    while(t--)  solve();
    return 0;
}