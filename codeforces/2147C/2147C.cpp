#include <bits/stdc++.h>
using namespace std;
int t, n;
string s;
void solve() {
    cin >> n >> s;
    vector<int> dp(n + 1, 0);
    dp[0] = 1;
    for(int i = 0; i < n; i++) {
        if(dp[i] == 0)  continue;
        if(s[i] == '1')
            dp[i + 1] = 1;
        else {
            if(i == 0 || s[i - 1] == '0')   dp[i + 1] = 1;
            if(i == n - 1 || s[i + 1] == '0')   dp[i + 1] = 1;
            if(i + 2 < n && s[i + 1] == '1' && s[i + 2] == '0')
                dp[i + 3] = 1;
        }
    }
    cout << (dp[n] == 1 ? "YES" : "NO") << '\n';
    return;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> t;
    while(t--)  solve();
    return 0;
}