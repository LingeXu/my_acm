#include <bits/stdc++.h>
using namespace std;
int t, l, a, b;
void solve() {
    cin >> l >> a >> b;
    a = a % l;
    b = b % l;
    if(a == 0 || b == 0) {
        cout << 1 << '\n';
        return;
    }
    int lcm = a / gcd(a, b) * b;
    lcm = lcm % l;
    int ans = 0, cur = 0;
    vector<char> u(l, 0);
    for(int i = 0; i < l; i++) {
        cur = i * lcm % l;

        //cout << "cur = " << cur << '\n';

        u[cur] = 1;
    }
    for(int i = 0; i < l; i++)
        if(u[i] == 1)
            ans++;
    cout << ans << '\n';
    return;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> t;
    while(t--)  solve();
    return 0;
}