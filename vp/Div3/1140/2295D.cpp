#include <bits/stdc++.h>
using namespace std;
#define int long long
int t, n;
string s;
void solve() {
    cin >> n >> s;
    int ans = 0;
    for(int i = 0; i < n; ) {
        if(s[i] == 'U' || s[i] == 'D'){
            i++;
            continue;
        }
        int j = i + 1;
        while(j < n && (s[j] == 'L' || s[j] == 'R')) {
            if(s[j] != s[j - 1])    ans += j - i;
            j++;
        }
        i = j;
    }
    for(int i = 0; i < n; ) {
        if(s[i] == 'L' || s[i] == 'R') {
            i++;
            continue;
        }
        int j = i + 1;
        while(j < n && (s[j] == 'U' || s[j] == 'D')) {
            if(s[j] != s[j - 1])    ans += j - i;
            j++;
        }
        i = j;
    }
    cout << ans << '\n';
    return;
}
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> t;
    while(t--)  solve();
    return 0;
}