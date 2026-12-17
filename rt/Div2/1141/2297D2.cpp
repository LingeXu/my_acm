#include <bits/stdc++.h>
using namespace std;
#define int long long
const int INF = 1e9;
int t, n, m;
int exgcd(int a, int b, int &x, int &y) {
    //if(a >= b)  swap(a, b);
    if(a == 0) {
        x = 0;
        y = 1;
        return b;
    }
    int x1, y1;
    int g = exgcd(b % a, a, x1, y1);
    x = y1 - (b / a) * x1;
    y = x1;
    return g;
}
void solve() {
    cin >> n >> m;
    int sum = 0;
    vector<int> a(n);
    for(int &x : a) {
        cin >> x;
        sum += x;
    }
    if(n == 1) {
        cout << a[0] << '\n';
        cout << 0 << '\n';
        return;
    }
    int GCD = gcd(n - 1, m);
    int rem = sum % GCD;
    int ans = (m - 1) * n;
    int cur = ans % GCD;
    if(rem <= cur)  ans -= (cur - rem);
    else    ans += rem - cur - GCD;
    cout << ans << '\n';
    vector<int> b(n, m - 1);
    b[0] -= (n * (m - 1) - ans);

    /*for(int i : b)
        cout << i << ' ';
    cout << '\n';*/

    int x, y;
    exgcd(n - 1, m, x, y);
    int B = m / GCD;
    int C = (ans - sum) / GCD;
    int T = ((x % B + B) % B) * (C % m) % m;

    //cout << "T = " << T << '\n';

    for(int i = 0; i < n; i++)
        cout << ((a[i] + T - b[i]) % m + m) % m << ' ';
    cout << '\n';
    return;
}
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> t;
    while(t--)  solve();
    return 0;
}