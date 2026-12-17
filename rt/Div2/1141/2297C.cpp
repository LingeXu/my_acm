#include <bits/stdc++.h>
using namespace std;
int t, n;
void solve() {
    cin >> n;
    if(n == 1) {
        cout << 1 << '\n';
        return;
    }
    if(n % 4 == 0) {
        cout << 1 << '\n';
        return;
    }
    if(n % 4 == 3) {
        cout << 0 << '\n';
        return;
    }
    cout << 2 << '\n';
    return;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> t;
    while(t--)  solve();
    return 0;
}