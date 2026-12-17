#include <bits/stdc++.h>
using namespace std;
int t, n, a, b;
void solve() {
    cin >> n >> a >> b;
    int d = abs(a - b);
    if(d == 1) {
        cout << "NO\n";
        return;
    }
    if(d & 1) {
        cout << "NO\n";
    }
    else    cout << "YES\n";
    return;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> t;
    while(t--)  solve();
    return 0;
}