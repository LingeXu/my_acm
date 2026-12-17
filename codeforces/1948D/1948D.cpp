#include <bits/stdc++.h>
using namespace std;
int t;
string s;
void solve() {
    cin >> s;
    int n = s.size();
    for(int i = n / 2; i > 0; i--) {
        int run = 0;
        for(int j = 0; j + i < n; j++) {
            if(s[j] == '?' || s[j + i] == '?' || s[j] == s[i + j]) {
                run++;
                if(run >= i) {
                    cout << 2 * i << '\n';
                    return;
                }
            }
            else    run = 0;
        }
    }
    cout << 0 << '\n';
    return;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> t;
    while(t--)  solve();
    return 0;
}