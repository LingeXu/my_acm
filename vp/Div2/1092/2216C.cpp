#include <bits/stdc++.h>
using namespace std;
#define int long long
const int BIG = (1LL << 60);
int t, n, k, p, q;
void solve() {
    cin >> n >> k >> p >> q;
    if(p > q)   swap(p, q);
    vector<int> a, b;
    for(int i = 0; i < n; i++) {
        int x;
        cin >> x;
        a.push_back(x % p);
        b.push_back((x % q) % p);
    }
    int base = 0;
    for(int i = 0; i < n; i++)
        base += min(a[i], b[i]);
    vector<int> diff_a(n), diff_b(n);
    for(int i = 0; i < n; i++) {
        diff_a[i] = a[i] - min(a[i], b[i]);
        diff_b[i] = b[i] - min(a[i], b[i]);
    }
    vector<int> Pa(n + 1), Pb(n + 1);
    for(int i = 0; i < n; i++) {
        Pa[i + 1] = Pa[i] + diff_a[i];
        Pb[i + 1] = Pb[i] + diff_b[i];
    }
    int ans = BIG;
    for(int i = 0; i + k - 1 < n; i++) {
        ans = min(ans, base + Pa[i + k] - Pa[i]);
        ans = min(ans, base + Pb[i + k] - Pb[i]);
    }    
    cout << ans << '\n';
    return;
}
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> t;
    while(t--)  solve();
    return 0;
}