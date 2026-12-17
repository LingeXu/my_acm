#include <bits/stdc++.h>
using namespace std;
int t, n;
string s;
void solve() {
    cin >> n >> s;
    int cnt = 0;
    for(char c : s) {
        if(c == '(')    cnt++;
        else    cnt--;
    }
    if(cnt == 0)    cout << "YES\n";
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