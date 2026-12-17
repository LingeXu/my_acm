#include <bits/stdc++.h>
using namespace std;
#define int long long
int t, a, b, c;
void solve() {
    cin >> a >> b >> c;
    int ans = 0;
    if(a >= c) {
        ans += 4 * c;
        a -= c;
        if(b > a / 2) {
            cout << ans + 7 * (a / 2) + 3 * (b - a / 2) + ((a % 2 == 0) ? 0 : 2 )<< '\n';
            return;
        }
        else if(b < a / 2){
            cout << ans + 7 * b + 2 * (a - 2 * b) + 1 << '\n';
            return;
        }
        else {
            cout << ans + 7 * b + ((a % 2 == 1) ? 3 : 0) << '\n';
            return;
        }
        return;
    }
    else {
        ans += 4 * a;
        cout << ans + 3 * (b - a + c) << '\n';
        return;
    }
}
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> t;
    while(t--)  solve();
    return 0;
}