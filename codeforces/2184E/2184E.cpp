#include <bits/stdc++.h>
using namespace std;
#define int long long
const int INF = 1e9;
int t, n;
void solve() {
    cin >> n;
    vector<int> a(n);
    for(int &x : a)
        cin >> x;
    vector<int> b(n - 1);
    map< int, vector<int> > mp;
    for(int i = 1; i < n; i++) {
        b[i - 1] = abs(a[i] - a[i - 1]);
        mp[b[i - 1]].push_back(i - 1);
    }
    set< pair<int, int> > s;
    s.insert(make_pair(0, n - 2));
    int ans = n * (n - 1) / 2;
    cout << ans << ' ';
    for(int i = 2; i <= n - 1; i++) {
        auto it = mp.find(i - 1);
        if(it == mp.end()) {
            cout << ans << ' ';
            continue;
        }
        const vector<int> &vec = it->second;
        for(int idx : vec) {
            auto tmp = prev(s.lower_bound(make_pair(idx, INF)));
            if(tmp->first <= idx && tmp->second >= idx) {
                int sz = tmp->second - tmp->first + 1;
                ans -= sz * (sz + 1) / 2;
                int sz1 = idx - tmp->first, sz2 = tmp->second - idx;
                ans += sz1 * (sz1 + 1) / 2;
                ans += sz2 * (sz2 + 1) / 2;
                pair<int, int> seg1 = make_pair(tmp->first, idx - 1), seg2 = make_pair(idx + 1, tmp->second);
                if(tmp->first <= idx - 1)   s.insert(seg1);
                if(idx + 1 <= tmp->second)  s.insert(seg2);
                s.erase(tmp);
            }
            else {
                ans++;
                s.insert(make_pair(idx, idx));
            }
        }
        cout << ans << ' ';
    }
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