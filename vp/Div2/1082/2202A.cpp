#include <bits/stdc++.h>
using namespace std;
#define int long long
int t, x, y;
void solve() {
    cin >> x >> y;
    if(x + y < 0 || (x + y) % 3 != 0 || x < 2 * y || x < -4 * y) {
        cout << "NO\n";
        return;
    }
    cout << "YES\n";
    return;
}
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> t;
    while(t--)  solve();
    return 0;
}