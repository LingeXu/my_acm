#include <bits/stdc++.h>
using namespace std;
int t, n;
void solve() {
    cin >> n;
    vector<int> a(n), cnt(n + 1);
    for(int &x : a) {
        cin >> x;
        cnt[x]++;
    }
    string res(n, '0');
    if(cnt[1] == 0) {
        cout << res << '\n';
        return;
    }
    bool ok = true;
    for(int i = 1; i <= n; i++) {
        if(cnt[i] != 1) {
            ok = false;
            break;
        }
    }
    if(ok)  res[0] = '1';
    if(cnt[1] >= 1)
        res[n - 1] = '1';
    int l = 0, r = n - 1, cur = 1;
    while(l <= r && cur < n) {
        if(a[l] != cur && a[r] != cur)  break;
        if(a[l] == cur) {
            if(--cnt[cur] == 0 && cnt[cur + 1] >= 1) {
                res[n - cur - 1] = '1';
                l++;
                cur++;
                continue;
            }
            break;
        }
        if(a[r] == cur) {
            if(--cnt[cur] == 0 && cnt[cur + 1] >= 1) {
                res[n - cur - 1] = '1';
                r--;
                cur++;
                continue;
            }
            break;
        }
    }
    cout << res << '\n';
    return;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> t;
    while(t--)  solve();
    return 0;
}