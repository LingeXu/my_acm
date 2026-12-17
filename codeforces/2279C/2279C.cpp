#include <bits/stdc++.h>
using namespace std;
#define int long long
int t, n, k;
int sq(int x) {
    int res = 0;
    while(res * res < x)    res++;
    return res - 1;
}
void solve() {
    cin >> n >> k;
    vector<int> a(n);
    for(int &x : a)
        cin >> x;
    sort(a.begin(), a.end());
    int ans = 0;
    for(int i = 0; i < n - 1; i++)
        ans += a[i];
    int init = 0, start = min(a[n - 2], sq(k));
    for(int i = 0; i <= n - 3; i++)
        init += a[i] - min(a[i], start);

    //cout << "init = " << init << '\n';

    int pre = init;
    for(int i = start; i >= 1; i--) {
        int aim = (k % i == 0) ? (k / i - 1) : (k / i);
        int pos = upper_bound(a.begin(), a.begin() + n - 2, i) - a.begin();
        int bigger = n - 2 - pos;
        int cur = pre + (i == start ? 0 : bigger);
        pre = cur;
        ans = min(ans, cur + max(0LL, a[n - 1] - aim) + a[n - 2] - i);

        //cout << "i = " << i << ", ans = " << ans << ", cur = " << cur << '\n';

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