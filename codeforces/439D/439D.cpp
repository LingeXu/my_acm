#include <bits/stdc++.h>
using namespace std;
#define int long long
int t, n, m;
void solve() {
    cin >> n >> m;
    vector<int> a(n), b(m), Pa(n + 1), Pb(m + 2), opt;
    for(int &x : a) {
        cin >> x;
        opt.push_back(x);
    }
    sort(a.begin(), a.end());
    for(int i = 0; i < n; i++)
        Pa[i + 1] = Pa[i] + a[i];
    for(int &x : b) {
        cin >> x;
        opt.push_back(x);
    }
    sort(opt.begin(), opt.end());
    opt.erase(unique(opt.begin(), opt.end()), opt.end());
    sort(b.begin(), b.end());
    for(int i = m - 1; i >= 0; i--)
        Pb[i + 1] = Pb[i + 2] + b[i];
    int ans = LLONG_MAX, pos1 = 0, pos2 = 0;
    for(int i : opt) {
        while(pos1 < n && a[pos1] < i)  pos1++;
        while(pos2 < m && b[pos2] < i)  pos2++;
        ans = min(ans, pos1 * i - Pa[pos1] + Pb[pos2 + 1] - (m - pos2) * i);

        //cout << "i = " << i << ", ans = " << ans << '\n';
    }
    cout << max(0LL, ans) << '\n';
    return;
}
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    solve();
    return 0;
}