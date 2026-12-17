#include <bits/stdc++.h>
using namespace std;
#define int long long
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n;
    cin >> n;
    vector<int> a(n), b(n), c(n);
    for(int &x : a)
        cin >> x;
    sort(a.begin(), a.end());
    for(int &x : b)
        cin >> x;
    sort(b.begin(), b.end());
    for(int &x : c)
        cin >> x;
    sort(c.begin(), c.end());
    int ans = 0;
    for(int i = 0; i < n; i++) {
        int pos_a = lower_bound(a.begin(), a.end(), b[i]) - a.begin();
        int pos_b = n - (upper_bound(c.begin(), c.end(), b[i]) - c.begin());
        ans += pos_a * pos_b;
    }
    cout << ans << '\n';
    return 0;
}