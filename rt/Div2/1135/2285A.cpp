#include <bits/stdc++.h>
using namespace std;
int t, n;
void solve() {
    cin >> n;
    if(n <= 3) {
        cout << -1 << '\n';
        return;
    }
    for(int i = 1; i <= n; i++) {
        if(i == 1 || i == 4)
            cout << 5 - i << ' ';
        else    cout << i << ' ';
    }
    cout << '\n';
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> t;
    while(t--)  solve();
    return 0;
}