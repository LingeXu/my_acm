#include <bits/stdc++.h>
using namespace std;
#define int long long
int t, n, k;
void solve() {
    cin >> n >> k;
    vector<int> a(n), b(n), pref_sum(n + 1), suff_sum(n + 2);
    for(int &x : a)
        cin >> x;
    for(int &x : b)
        cin >> x;
    for(int i = 0; i < n; i++)
        pref_sum[i + 1] = pref_sum[i] + a[i];
    for(int i = n; i >= 1; i--) 
        suff_sum[i] = suff_sum[i + 1] + a[i - 1];
    vector<int> pref_mn(n + 1), suff_mn(n + 2);
    for(int i = 0; i <= n; i++) {
        if(i == 0)  pref_mn[i] = 0;
        else    pref_mn[i] = min(pref_mn[i - 1], pref_sum[i]);
    }
    for(int i = n + 1; i >= 1; i--) {
        if(i == n + 1)  suff_mn[i] = 0;
        else    suff_mn[i] = min(suff_mn[i + 1], suff_sum[i]);
    }
    int ans = -LLONG_MAX;
    for(int i = 1; i <= n; i++) 
        ans = max(ans, pref_sum[i] - pref_mn[i - 1] + suff_sum[i] - suff_mn[i + 1] + ((k % 2 == 1) ? abs(b[i - 1]) : 0) - a[i - 1]);
    cout << ans << '\n';
}
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> t;
    while(t--)  solve();
    return 0;
}