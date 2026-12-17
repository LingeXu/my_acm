#include <bits/stdc++.h>
using namespace std;
#define int long long
int t, a, b;
void solve() {
    cin >> a >> b;
    if(3 * a == 2 * b) {
        cout << "Bob\n";
        return;
    }
    if(a >= b) {
        cout << "Alice\n";
        return;
    }
    if(a * 3 < 2 * b) {
        cout << "Alice\n";
        return;
    }
    cout << "Bob\n";
    return;
}
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> t;
    while(t--)  solve();
    return 0;
}