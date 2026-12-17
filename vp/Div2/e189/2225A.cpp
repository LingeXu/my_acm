#include <bits/stdc++.h>
using namespace std;
#define int long long
int t, n, m;
void solve() {
    cin >> n >> m;
    if(m / n == 2) {
        cout << "NO\n";
    }
    else    cout << "YES\n";
    return;
}
signed main() {
    cin >> t;
    while(t--)  solve();
    return 0;
}