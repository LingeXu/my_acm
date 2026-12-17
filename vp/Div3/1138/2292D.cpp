#include <bits/stdc++.h>
using namespace std;
#define int long long
int t, n;
void solve() {
    cin >> n;
    vector<int> a(n), b(n);
    for(int &x : a)
        cin >> x;
    for(int &x : b)
        cin >> x;
    vector<int> dp(n + 1, LLONG_MIN);
    dp[n] = max(a[n - 1] - b[n - 1], 0LL);
    for(int i = n - 1; i >= 1; i--)
        dp[i] = max(a[i - 1] - b[i - 1] + dp[i + 1], -dp[i + 1]);
    if(dp[1] > 0)   cout << "Sunny" << '\n';
    else if(dp[1] < 0)  cout << "Aubrey" << '\n';
    else    cout << "Draw" << '\n';
    return;
}
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> t;
    while(t--)  solve();
    return 0;
}