#include <bits/stdc++.h>
using namespace std;
#define int long long
int t, x, k;
void solve() {
    cin >> x >> k;
    int mn = k / 2 * 3 + ((k % 2 == 1) ? 1 : 0);
    int mx = k / 2 * 5 + ((k % 2 == 1) ? 3 : 0);
    if(x > mx || x < mn)    cout << "NO\n";
    else    cout << "YES\n";
    return;
}
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> t;
    while(t--)  solve();
    return 0;
}