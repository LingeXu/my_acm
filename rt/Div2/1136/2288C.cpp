#include <bits/stdc++.h>
using namespace std;
#define int long long
int t, n, x, ans = 0;
void solve() {
    cin >> n >> x;
    vector<int> a(n);
    for(int i = 0; i < n; i++) {
        cin >> a[i];
        a[i] = a[i] / x + ((a[i] % x == 0) ? 0 : 1);
    }
    sort(a.begin(), a.end());
    int ans = 0;
    for(int i = 0; i < n - 1; i++) 
        ans = max(ans, a[i] - (i + 1));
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