#include <bits/stdc++.h>
using namespace std;
#define int long long
int t, h, d;
bool check(int x) {
    int step = d / x;
    int cnt = d % x;
    if(cnt * (1 + step + 1) * (step + 1) / 2 + (x - cnt) * (1 + step) * step / 2 >= x - 1 + h)  return false;
    return true;
}
void solve() {
    cin >> h >> d;
    int add = ((h == 1) ? 1 : 0);
    h += add;
    int l = 1, r = d, ans = -1;
    while(l <= r) {
        int mid = (l + r) / 2;
        if(check(mid)) {
            ans = mid;
            r = mid - 1;
        }
        else    l = mid + 1;
    }
    cout << d + ans - 1 + add << '\n';
    return;
}
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> t;
    while(t--)  solve();
    return 0;
}