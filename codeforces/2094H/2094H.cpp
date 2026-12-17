#include <bits/stdc++.h>
using namespace std;
#define int long long
int t, n, q;
vector< vector<int> > divisor(100001, vector<int>());
void init() {
    for(int i = 2; i <= 100000; i++) 
        for(int j = i; j <= 100000; j += i)
            divisor[j].push_back(i);
}
void solve() {
    cin >> n >> q;
    vector<int> a(n + 1);
    vector< vector<int> > pos(100001, vector<int>());
    for(int i = 1; i <= n; i++) {
        cin >> a[i];
        pos[a[i]].push_back(i);
    }
    for(int i = 0; i < q; i++) {
        int k, l, r;
        cin >> k >> l >> r;
        int ans = 0, cur = l, val = k;
        while(cur <= r) {
            int cand = r + 1;
            for(int fac : divisor[val]) {
                auto it = lower_bound(pos[fac].begin(), pos[fac].end(), cur);
                if(it == pos[fac].end() || *it > r)
                    continue;
                cand = min(cand, *it);
            }
            ans += val * (cand - cur);
            cur = cand;
            if(cand <= r) {
                while(val % a[cand] == 0) 
                    val /= a[cand];
                ans += val;
                cur++;
            }

            //cout << "cur = " << cur << ", ans = " << ans << '\n';

        }
        cout << ans << '\n';
    }
    return;
}
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    init();
    cin >> t;
    while(t--)  solve();
    return 0;
}