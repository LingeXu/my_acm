#include <bits/stdc++.h>
using namespace std;
#define int long long
int t, n, k, m;
void solve() {
    cin >> n >> k >> m;
    if(k > m) {
        cout << "NO\n";
        return;
    }
    cout << "YES\n";
    for(int i = 1; i <= n; i++) {
        if(i % k == 0)
            cout << m - k + 1 << ' ';
        else    cout << 1 << ' ';
    }
    cout << '\n';
    return;
}
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> t;
    while(t--)  solve();
    return 0;
}