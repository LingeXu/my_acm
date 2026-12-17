#include <bits/stdc++.h>
using namespace std;
int t, n;
string s;
void solve() {
    cin >> n >> s;
    int ans = 0;
    char c;
    for(int i = 0; i < n;) {
        ans++;
        int j = i + 1;
        c = s[i];
        while(j < n && s[j] != c) {
            c = s[j];
            j++;
        }
        i = j;
    }
    cout << ans - ((s[0] == 'R') ? 1 : 0) << '\n';
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> t;
    while(t--)  solve();
    return 0;
}