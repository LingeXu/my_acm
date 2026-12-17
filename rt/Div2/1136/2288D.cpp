#include <bits/stdc++.h>
using namespace std;
#define int long long
int t, n;
void solve() {
    cin >> n;
    vector<int> a(n), pref_sum(n + 1), suff_sum(n + 2);
    int sum = 0;
    for(int i = 0; i < n; i++) {
        cin >> a[i];
        sum += a[i];
        pref_sum[i + 1] = pref_sum[i] + a[i];
    }
    auto check = [&](int x) {
        auto pos1 = lower_bound(pref_sum.begin(), pref_sum.end(), sum - x);
        if(pos1 == pref_sum.end())  return false;
        reverse(suff_sum.begin(), suff_sum.end());
        auto pos2 = lower_bound(suff_sum.begin(), suff_sum.end(), sum - x);
        if(pos2 == suff_sum.end()) {
            reverse(suff_sum.begin(), suff_sum.end());
            return false;
        }
        int tmp = *pos1 + *pos2;
        reverse(suff_sum.begin(), suff_sum.end());
        return tmp <= x;
    };
    for(int i = n - 1; i >= 0; i--) 
        suff_sum[i + 1] = suff_sum[i + 2] + a[i];
    int ans = sum;
    int l = 0, r = sum;
    while(l <= r) {
        int mid = (l + r) / 2;
        if(check(mid)) {
            ans = mid;
            r = mid - 1;
        }
        else    l = mid + 1;
    }
    cout << ans << '\n';
}
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> t;
    while(t--)  solve();
    return 0;
}