#include <bits/stdc++.h>
using namespace std;
int t, n, k;
void solve() {
    cin >> n >> k;
    vector<int> a(n + 1);
    for(int i = 1; i <= n; i++)
        cin >> a[i];
    vector<int> b(k + 1);
    for(int i = 1; i <= k; i++)
        cin >> b[i];
    sort(a.begin() + 1, a.end());
    int ans = 0;
    for(int i = n; i >= 1; i--) {
        if(a[i] == a[i - 1])    continue;
        ans = max(ans, (n - i + 1 + b[a[i]] - 1) / b[a[i]]);
    }
    cout << ans << '\n';
    vector< vector<int> > rec(ans, vector<int>());
    for(int i = n; i >= 1; i--) {
        int idx = n - i;
        rec[idx % ans].push_back(a[i]);
    }
    for(int i = 0; i < ans; i++) {
        cout << (int)rec[i].size() << ' ';
        for(int j : rec[i])
            cout << j << ' ';
        cout << '\n';
    }
    return;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    solve();
    return 0;
}