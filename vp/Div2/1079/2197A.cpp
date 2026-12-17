#include <bits/stdc++.h>
using namespace std;
#define int long long
int t, n;
void solve() {
    cin >> n;
    int cur = 9;
    while(cur <= n)  cur = cur * 10 + 9;
    cur = (cur - 9) / 10;
    while(n > 0 && cur > 0) {
        if(n / cur >= 10) {
            cout << 0 << '\n';
            return;
        }
        n %= cur;
        cur = (cur - 9) / 10;
    }
    if(n != 0 && cur == 0)  cout << 0 << '\n';
    else    cout << 10 << '\n';
    return;
}
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> t;
    while(t--)  solve();
    return 0;
}