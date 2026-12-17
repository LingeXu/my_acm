#include <bits/stdc++.h>
using namespace std;
int t, n, k;
void solve() {
    cin >> n >> k;
    if(n == 1) {
        if(k != 1) {
            cout << "NO\n";
            return;
        }
        cout << "YES\n";
        cout << "1 1\n";
        return;
    }
    if(k < n || k >= 2 * n) {
        cout << "NO\n";
        return;
    }
    cout << "YES\n";
    if(k == n) {
        for(int i = 1; i <= n; i++)
            cout << i << ' ' << i << ' ';
        cout << '\n';
        return;
    }
    int cnt = n - (2 * n - 1 - k);
    cout << 1 << ' ';
    for(int i = 2; i <= cnt; i++)
        cout << i << ' ' << i - 1 << ' ';
    cout << cnt << ' ';
    for(int i = cnt + 1; i <= n; i++)
        cout << i << ' ' << i << ' ';
    cout << '\n';
    return;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> t;
    while(t--)  solve();
    return 0;
}