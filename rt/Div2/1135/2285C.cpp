#include <bits/stdc++.h>
using namespace std;
#define int long long
const int MOD = 1e9 + 7;
int t, n;
int quick_pow(int a, int p) {
    int base = a % MOD, res = 1;
    while(p) {
        if(p & 1)   res = res * base % MOD;
        p >>= 1;
        base = base * base % MOD;
    }
    return res;
}
void solve() {
    cin >> n;
    vector<int> a(n);
    for(int i = 0; i < n; i++)
        cin >> a[i];
    sort(a.begin(), a.end());
    int idx = -1;
    for(int i = 0; i < n - 1; i++)
        if(a[i] == a[i + 1])
            idx = i + 1;
    vector<int> b;
    for(int i = idx + 1; i < n; i++) {
        b.push_back(a[i]);
    }
    int ans = 1;
    int m = (int)b.size();
    for(int i = 0; i < m; i++) {
        ans = (ans + quick_pow(b[i] - 1, m - i)) % MOD;
    }
    cout << ans % MOD << '\n';
}
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> t;
    while(t--)  solve();
    return 0;
}