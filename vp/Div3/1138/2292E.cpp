#include <bits/stdc++.h>
using namespace std;
#define int long long
int t, a, y, k;
bool check(int x) {
    int step = x / (k + 1);
    int cnt = x % (k + 1);

    int s = (1LL << step) - 1;
    int rem = (1LL << (step + 1)) - 1;
    int sum = s * (k + 1 - cnt) + rem * cnt;
    return sum < a + x * y;
}
void solve() {
    cin >> a >> y >> k;
    int l = k + 1, r = 30 * (k + 1), ans = -1;
    while(l <= r) {
        int mid = (l + r) / 2;
        if(check(mid)) {
            ans = mid;
            l = mid + 1;
        }
        else    r = mid - 1;
    }
    cout << ans * y + a << '\n';
    return;
}
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> t;
    while(t--)  solve();
    return 0;
}