#include <bits/stdc++.h>
using namespace std;
#define int long long
int t, n, x;
void solve() {
    cin >> n >> x;
    vector<int> a(n);
    for(int &x : a)
        cin >> x;
    string ans;
    ans += '-';
    for(int i = 1; i < n; i++) {
        if(a[i] >= a[i - 1]) {
            ans += '-';
            continue;
        }
        if(min(a[i] + x, a[i] * x) >= a[i - 1]) {
            if(a[i] + x <= a[i] * x)    ans += '+';
            else    ans += '*';
            a[i] = min(a[i] + x, a[i] * x);
            continue;
        }
        if(max(a[i] + x, a[i] * x) >= a[i - 1]) {
            if(a[i] + x >= a[i] * x)    ans += '+';
            else    ans += '*';
            a[i] = max(a[i] + x, a[i] * x);
            continue;
        }
        cout << -1 << '\n';
        return;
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