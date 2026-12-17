#include <bits/stdc++.h>
using namespace std;
int t, l,a , b;
void solve() {
    cin >> l >> a >> b;
    int ans = -1;
    for(int i = 0; i < l; i++) {
        int cur = (a + b * i) % l;
        ans = max(ans, cur);
    }
    cout << ans << '\n';
}
int main() {
    cin >> t;
    while(t--)  solve();
    return 0;
}