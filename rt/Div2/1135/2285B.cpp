#include <bits/stdc++.h>
using namespace std;
#define int long long
int t, n, k;
string s;
void solve() {
    int cnt_0 = 0, cnt_1 = 0;
    cin >> n >> k >> s;
    for(char c : s) {
        if(c == '0')    cnt_0++;
        else    cnt_1++;
    }
    if(cnt_0 <= k || cnt_1 <= k) {
        cout << n * (n - 1) / 2 + n + 1 << '\n';
        return;
    }
    int ans1 = (cnt_0 + k) * (cnt_0 + k - 1) / 2 + cnt_0 + k + (cnt_1 - k) * (cnt_1 - k - 1) / 2 + cnt_1 - k + 1;
    int ans2 = (cnt_0 - k) * (cnt_0 - k - 1) / 2 + cnt_0 - k + (cnt_1 + k) * (cnt_1 + k - 1) / 2 + cnt_1 + k + 1;
    cout << max(ans1, ans2) << '\n';
    return;
}
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> t;
    while(t--)  solve();
    return 0;
}