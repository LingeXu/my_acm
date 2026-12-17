#include <bits/stdc++.h>
using namespace std;
int t, x, y, m;
string s;
void solve() {
    cin >> x >> y >> m >> s;
    int ans = x + y;
    for(int i = 0; i < m; i++) {
        if(s[i] == '+') {
            if(y > 0)   y++;
            else if(x > 0) {
                x--;
                y++;
            }
        }
        else {
            if(y > 1) {
                y--;
                x++;
            }
            else if(y == 1) {
                if(x > 0) {
                    x--;
                }
                else {
                    x++;
                    y--;
                }
            }
            else if(y == 0 && x >= 1) {
                x--;
            }

        }
        ans = max(ans, x + y);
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