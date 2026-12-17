#include <bits/stdc++.h>
using namespace std;
#define int long long
int t, n, m;
void solve() {
    cin >> n >> m;
    vector< pair<int, int> > p(n);
    for(auto &[x, y] : p)
        cin >> x >> y;
    auto cmp = [&](const auto &p1, const auto &p2) {
        return p1.second > p2.second;
    };
    sort(p.begin(), p.end(), cmp);
    int ans = 0, cand = 0;
    priority_queue<int, vector<int>, greater<int>> pq;
    for(int i = 0; i < n; ) {
        int j = i;
        while(j < n && p[i].second == p[j].second) {
            pq.push(p[j].first);
            cand += p[j].first;
            j++;
        }
        while(pq.size() > p[i].second + 1) {
            cand -= pq.top();
            pq.pop();
        }
        ans = max(ans, cand);
        i = j;
    }

    //cout << "ans = " << ans << '\n';

    while(!pq.empty())  pq.pop();
    vector<int> mx(n + 1);
    int j = 0, cur = 0;
    for(int i = n; i >= 0; i--) {
        while(j < n && p[j].second >= i) {
            pq.push(p[j].first);
            cur += p[j].first;
            j++;
        }
        while(pq.size() > i) {
            cur -= pq.top();
            pq.pop();
        }

        //cout << "i = " << i << ", sz = " << pq.size() << '\n';

        mx[i] = cur;

    }
    vector<int> P(n + 1);
    for(int i = 1; i <= n; i++)
        P[i] = max(P[i - 1], mx[i]);

    //cout << "mx[1] = " << mx[1] << '\n';

    for(int i = 0; i < m; i++) {
        int x, y;
        cin >> x >> y;
        cout << max(ans, P[y] + x) << ' ';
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