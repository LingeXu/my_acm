#include <bits/stdc++.h>
using namespace std;
int t, x, y;
void solve() {
    cin >> x >> y;
    if(x == 0 && y == 1) {
        cout << "YES\n";
        return;
    }
    if((x + y) % 2 == 0 && x == 0) {
        cout << "NO\n";
        return;
    }
    if(x > y) {
        cout << "NO\n";
        return;
    }
    cout << "YES\n";
    int diff = (x + y) / 2 - x;
    int cnt = x + y - diff * 2;
    for(int i = 1; i < cnt; i++)
        cout << i << ' ' << i + 1 << '\n';
    for(int i = cnt + 1; i <= x + y; i++)
        cout << cnt << ' ' << i << '\n';
    return;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> t;
    while(t--)  solve();
    return 0;
}