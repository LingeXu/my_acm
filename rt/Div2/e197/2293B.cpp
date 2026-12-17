#include <bits/stdc++.h>
using namespace std;
#define int long long
int t, n, k;
void solve() {
    cin >> n >> k;
    if(k > n + 1) {
        cout << "NO\n";
        return;
    }
    cout << "YES\n";
    cout << n + 1 << '\n';
    cout << 1 << ' ';
    int cur = 3;
    for(int i = 1; i <= n; i++) {
        cout << cur << ' ';
        cur <<= 1;
    }
    cout << '\n';
    return;
}
signed main() {
    cin >> t;
    while(t--)  solve();
    return 0;
}