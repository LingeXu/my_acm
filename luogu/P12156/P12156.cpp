#include <bits/stdc++.h>
using namespace std;
int t, n;
void solve() {
    cin >> n;
    int cur = 0;
    for(int i = 0; i < n; i++) {
        int x;
        cin >> x;
        cur ^= x;
    }
    if(cur == 0)    cout << "YES\n";
    else    cout << "NO\n";
    return;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> t;
    while(t--)  solve();
    return 0;
}