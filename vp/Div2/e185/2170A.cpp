#include <bits/stdc++.h>
using namespace std;
int t, n;
void solve() {
    cin >> n;
    if(n == 1) {
        cout << 1 << '\n';
        return;
    }
    if(n == 2) {
        cout << 9 << '\n';
        return;
    }
    cout << max(3 * n * n - 1 - n, max(4 * n * n - 3 - (n + 1), 5 * (n * n - n - 1))) << '\n';
    return;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> t;
    while(t--)  solve();
    return 0;
}