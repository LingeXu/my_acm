#include <bits/stdc++.h>
using namespace std;
#define int long long
int t, n;
void solve() {
    cin >> n;
    vector<int> a(n);
    for(int &x : a)
        cin >> x;
    int ans = 0;
    for(int i = 0; i < n;) {
        ans++;
        int j = i + 1;
        while(j < n && a[j] > a[i] && a[j] <= a[j - 1] + 1) j++;
        i = j;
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