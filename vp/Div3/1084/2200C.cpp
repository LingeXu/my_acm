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
    int cnt = 0;
    while(cnt <= n / 2) {

        //cout << "s = " << s << '\n';

        cnt++;
        if(s.empty()) {
            cout << "YES\n";
            return;
        }
        for(int i = 0; i < s.size() - 1; i++) {
            if(s[i] == s[i + 1]) {
                auto it1 = s.begin() + i;
                it1 = s.erase(it1);
                s.erase(it1);
                break;
            }
        }
    }
    cout << "NO\n";
    return;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> t;
    while(t--)  solve();
    return 0;
}