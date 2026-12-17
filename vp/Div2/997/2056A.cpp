#include <bits/stdc++.h>
using namespace std;
int t, n, m;
void solve() {
    cin >> n >> m;
    int l = m, r = m;
    for(int i = 1; i <= n; i++) {
        int x, y;
        cin >> x >> y;
        if(i == 1)  continue;
        if(x > m || y > m) {
            l += m;
            y += m;
            continue;
        }
        l += x;
        r += y;
    }
    cout << 2 * (l + r) << '\n';
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> t;
    while(t--)  solve();
    return 0;
}