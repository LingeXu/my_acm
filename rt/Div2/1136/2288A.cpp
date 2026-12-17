#include <bits/stdc++.h>
using namespace std;
#define int long long
int t, n;
void solve() {
    cin >> n;
    int ans = n;
    for(int i = 1; i <= n; i++) {
        int cur;
        if(i % 2 == 1)
            cur = n / i + (i - 1) / 2 + ((n % i == 0) ? 0 : 1);
        else {
            int base = 2 * n / i + (((2 * n) % i == 0) ? 0 : 1);
            cur = (base + i - 1) / 2 + (((base + i - 1) % 2 == 0) ? 0 : 1);
        }
        ans = min(ans, i + cur - 1);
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