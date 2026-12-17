#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int t, q;
ll S;
void solve() {
    cin >> S >> q;
    vector<ll> d;
    d.push_back(0);
    for(ll i = 1; i * i <= S; i++) {
        if(S % i != 0)  continue;
        d.push_back(i);
        if(i * i != S) 
            d.push_back(S / i);
    }
    sort(d.begin(), d.end());
    int m = d.size();
    vector<ll> P(m);
    for(int i = 1; i < m; i++) 
        P[i] = P[i - 1] + (ll)(d[i] - d[i - 1]) * (S / d[i]);
    auto gp = [&](ll i) -> ll {
        if(i <= 0)  return 0;
        auto it = lower_bound(d.begin(), d.end(), i);
        int pos = int(it - d.begin());
        return P[pos - 1] + (i - d[pos - 1]) * (S / d[pos]);
    };
    for(int i = 0; i < q; i++) {
        ll x, y;
        cin >> x >> y;
        auto it = lower_bound(d.begin(), d.end(), y);
        ll s = S / (*it);
        if(x <= s) {
            cout << (ll)x * y << '\n';
            continue;
        }
        cout << (ll)s * y + gp(x) - gp(s) << '\n'; 
    }
    return;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> t;
    while(t--)  solve();
    return 0;
}