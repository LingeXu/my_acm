#include <bits/stdc++.h>
using namespace std;
#define int long long
int t, n, k, l;
void solve() {
    cin >> n >> k >> l;
    vector<int> a(n);
    for(int i = 0; i < n; i++) {
        int x;
        cin >> x;
        a[i] = 2 * x;
    }
    k *= 2;
    l *= 2;
    int ans = a[0] + max(0LL, l - k);
    int pos = k, ti = a[0];
    for(int i = 1; i < n; i++) {
        int L = a[i] - ti, R = a[i] + ti;
        if(pos < L) {
            ti += (L - pos) / 2;
            pos += (L - pos) / 2 + k;
        }
        else if(pos > R)    pos = max(pos, R + k);
        else    pos += k;
        if(pos >= l)    ans = min(ans, ti);
        else    ans = min(ans, ti + l - pos);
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