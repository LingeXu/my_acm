#include <bits/stdc++.h>
using namespace std;
int t, n;
string s;
void solve() {
    cin >> n >> s;
    for(int i = 0; i < n; i++) {
        if(s[i] != s[0]) {
            cout << i << '\n';
            return;
        }
    }
    cout << n << '\n';
}
int main() {
    cin >> t;
    while(t--)  solve();
    return 0;
}