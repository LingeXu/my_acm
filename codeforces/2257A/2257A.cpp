#include <bits/stdc++.h>
using namespace std;
int t, n, m;
void solve() {
    cin >> n >> m;
    vector<char> ok(26);
    for(int i = 0; i < n; i++) {
        string s;
        cin >> s;
        ok[s[0] - 'a'] = 1;
    }
    bool has = true;
    for(int i = 0; i < m; i++) {
        string s;
        cin >> s;
        for(char c : s)
            if(!ok[c - 'A']) 
                has = false;
    }
    if(has)  cout << "YES\n";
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