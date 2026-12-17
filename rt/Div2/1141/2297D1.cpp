#include <bits/stdc++.h>
using namespace std;
#define int long long
const int INF = 1e9;
int t, n, m;
void solve() {
    cin >> n >> m;
    int sum = 0;
    vector<int> a(n);
    for(int &x : a) {
        cin >> x;
        sum += x;
    }
    if(n == 1) {
        cout << a[0] << '\n';
        return;
    }
    int GCD = gcd(n - 1, m);
    int rem = sum % GCD;
    int ans = (m - 1) * n;
    int cur = ans % GCD;
    if(rem <= cur) {
        cout << ans - (cur - rem) << '\n';
        return;
    }
    cout << ans + (rem - cur) - GCD << '\n';
    return;
}
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> t;
    while(t--)  solve();
    return 0;
}