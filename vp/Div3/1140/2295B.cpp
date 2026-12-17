#include <bits/stdc++.h>
using namespace std;
#define int long long
const int INF = 1e9;
int t, n;
void solve() {
    cin >> n;
    vector< pair<int, int> > rec;
    for(int i = 0; i < n; i++) {
        int x;
        cin >> x;
        rec.push_back({x, i});
    }
    auto cmp = [&](const auto &p1, const auto &p2) {
        return p1.first > p2.first;
    };
    sort(rec.begin(), rec.end(), cmp);
    int ans = 0;
    int cur = 0;
    for(int i = 0; i < n; i++) {
        ans += abs(rec[i].second - cur);
        cur = rec[i].second;
    }
    cout << ans << '\n';
    return;
}
signed main() {
    cin >> t;
    while(t--)  solve();
    return 0;
}