#include <bits/stdc++.h>
using namespace std;
int t, n;
string s;
void solve() {
    cin >> n >> s;
    int ans = 0;
    for(char c : s)
        if(c == '1')
            ans++;
    for(int i = 0; i < n; i++) {
        if(s[i] == '1') continue;
        if((i == 0 || s[i - 1] == '0') && (i == n - 1 || s[i + 1] == '0')) {
            ans++;
            if(i + 1 < n)   s[i + 1] = '1';
        }
    }
    cout << ans << '\n';
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> t;
    while(t--)  solve();
    return 0;
}