#include <bits/stdc++.h>
using namespace std;
int t, n;
string s;
void solve() {
    cin >> n >> s;
    if(s[0] == '0') {
        cout << -1 << '\n';
        return;
    }
    for(int i = 1; i < n; i++) {
        if(s[i] == '0' && s[i - 1] == '0') {
            cout << -1 << '\n';
            return;
        }
    }
    bool ok = true;
    for(int i = 0; i < n; ) {
        if(s[i] == '0') {
            i++;
            continue;
        }
        int j = i;
        while(j < n && s[i] == s[j])    j++;
        if(i - 1 >= 0 && s[i - 1] != '0' && s[i - 1] != s[i]) {
            ok = false;
            break;
        }
        if(j < n && s[j] != '0' && s[j] != s[i]) {
            ok = false;
            break;
        }
        if((j - i) % 2 == 0 && j < n) {
            ok = false;
            break;
        }
        i = j;
    }
    if(ok) {
        cout << 1 << '\n';
        return;
    }
    for(int i = 0; i + 3 < n; i++) {
        if(s[i] == '+' && s[i + 1] == '-' && s[i + 2] == '-' && s[i + 3] == '+') {
            cout << 3 << '\n';
            return;
        }
        if(s[i] == '-' && s[i + 1] == '+' && s[i + 2] == '+' && s[i + 3] == '-') {
            cout << 3 << '\n';
            return;
        }
    }
    cout << 2 << '\n';
    return;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> t;
    while(t--)  solve();
    return 0;
}