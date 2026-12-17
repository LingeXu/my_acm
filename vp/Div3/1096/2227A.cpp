#include <bits/stdc++.h>
using namespace std;
int t, x, y;
void solve() {
    cin >> x >> y;
    int dx = x, dy = y;
    if(dx < 0 || dy < 0) {
        cout << "NO\n";
        return;
    }
    if(dx % 2 == 1 && dy % 2 == 1) {
        cout << "NO\n";
        return;
    }
    cout << "YES\n";
    return;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> t;
    while(t--)  solve();
    return 0;
}