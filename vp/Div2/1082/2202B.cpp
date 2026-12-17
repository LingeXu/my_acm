#include <bits/stdc++.h>
using namespace std;
int t, n;
string s;
void solve() {
    cin >> n >> s;
    int start = ((n % 2 == 0) ? 0 : 1);
    if(n % 2 == 1 && s[0] == 'b') {
        cout << "NO\n";
        return;
    }
    for(int i = start; i < n; i += 2) {
        if(s[i] == '?' && s[i + 1] == '?')  continue;
        if(s[i] == s[i + 1]) {
            cout << "NO\n";
            return;
        }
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