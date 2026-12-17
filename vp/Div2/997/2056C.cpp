#include <bits/stdc++.h>
using namespace std;
int t, n;
void solve() {
    cin >> n;
    if(n == 6) {
        cout << 1 << ' ' << 1 << ' ' << 2 << ' ' << 3 << ' ' << 1 << ' ' << 2 << '\n';
        return;
    }
    for(int i = 1; i <= n - 2; i++)
        cout << i << ' ';
    cout << 1 << ' ' << 2 << '\n';
    return;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> t;
    while(t--)  solve();
    return 0;
}