#include <bits/stdc++.h>
using namespace std;
#define int long long
const int INF = 1e18;
int t, n, m, ans;
void solve() {
    ans = 0;
    cin >> n >> m;
    vector<int> a(n), b(m), c(m);
    for(int &x : a)
        cin >> x;
    for(int &x : b)
        cin >> x;
    for(int &x : c)
        cin >> x;
    sort(a.begin(), a.end());
    multiset<int> sword(a.begin(), a.end());
    vector<int> ord(m);
    iota(ord.begin(), ord.end(), 0);
    auto cmp = [&](int i, int j) {
        if(b[i] != b[j])    return b[i] < b[j];
        return c[i] < c[j];
    };
    sort(ord.begin(), ord.end(), cmp);
    for(int i = 0; i < m; i++) {
        int idx = ord[i];
        if(c[idx] == 0)
            continue;
        auto it = sword.lower_bound(b[idx]);
        if(it == sword.end())   break;
        ans++;
        sword.insert(max(*it, c[idx]));
        sword.erase(it);
    }
    vector<int> rest(sword.begin(), sword.end());
    vector<int> d;
    for(int i = 0; i < m; i++)
        if(c[i] == 0)
            d.push_back(b[i]);
    sort(d.begin(), d.end());
    int i = 0, j = 0;
    while(i < rest.size() && j < d.size()) {
        while(i < rest.size() && rest[i] < d[j])    i++;
        if(i < rest.size())
            ans++;
        i++;
        j++;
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