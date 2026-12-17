#include <bits/stdc++.h>
using namespace std;
#define int long long
int t, n;
int get_ans(int l, int r) {
    return (l + r) * (r - l + 1) / 2;
}
void solve() {
    cin >> n;
    vector<int> a(n);
    int sum = 0, mx = 0;
    map< int, vector<int> > mp;
    for(int i = 0; i < n; i++) {
        cin >> a[i];
        sum += a[i];
        mx = max(mx, a[i]);
        mp[a[i]].push_back(i);
    }
    int ans = 0, pre_ans = 0, pre_cnt = 0;
    vector<int> c(n + 1);
    for(int i = mx; i >= 1; i--) {
        vector<int> vec = mp[i];
        int cur_ans = pre_ans, cur_cnt = pre_cnt;
        for(int x : vec) {
            cur_ans += x;
            cur_cnt++;
        }
        c[i] = cur_cnt;
        //cout << "cur_ans = " << cur_ans << ", cur_cnt = " << cur_cnt << '\n';
        int fi = get_ans(n - cur_cnt, n - 1) - cur_ans;
        ans += fi;
        //cout << "ans = " << ans << '\n';
        pre_ans = cur_ans;
        pre_cnt = cur_cnt;
    }
    int best = 0;
    for (int i = 0; i < n; i++) 
        best = max(best, i - (n - c[a[i]]));
    cout << ans + best << '\n';
    return;
}
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> t;
    while(t--)  solve();
    return 0;
}