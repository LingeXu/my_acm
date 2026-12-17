#include <bits/stdc++.h>
using namespace std;
int t, n;
string s;
void solve() {
    cin >> n >> s;
    if(n & 1) {
        cout << "NO\n";
        return;
    }
    bool ok1 = true, ok2 = true;
    for(int i = 0; i < n; i++) {
        if(i % 2 == 0 && s[i] != '0')    ok1 = false;
        if(i % 2 == 1 && s[i] != '1')   ok1 = false;
        if(i % 2 == 0 && s[i] != '1')   ok2 = false;
        if(i % 2 == 1 && s[i] != '0')    ok2 = false;
    }
    if(ok1 || ok2) {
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