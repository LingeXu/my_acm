#include <bits/stdc++.h>
using namespace std;
#define int long long
int t, n, k;
void solve() {
    cin >> n >> k;
    vector<int> a(n), b(n);
    for(int &x : a)
        cin >> x;
    for(int &x : b)
        cin >> x;
    int idx = -1, mx = 0;
    for(int i = 0; i < n; i++) {
        if(b[i] == 1 && a[i] > mx) {
            mx = a[i];
            idx = i;
        }
    }
    vector<int> rem;
    for(int i = 0; i < idx; i++)
        rem.push_back(a[i]);
    for(int i = idx + 1; i < n; i++)
        rem.push_back(a[i]);
    sort(rem.begin(), rem.end());
    int ans1 = ((mx > 0) ? (mx + k + rem[n / 2 - 1]) : -1);

    //cout << "ans1 = " << ans1 << '\n';

    idx = -1, mx = 0;
    for(int i = 0; i < n; i++) {
        if(b[i] == 0 && a[i] > mx) {
            mx = a[i];
            idx = i;
        }
    }
    vector<int> zero, one;
    for(int i = 0; i < n; i++) {
        if(i == idx)    continue;
        if(b[i] == 0)   zero.push_back(a[i]);
        else    one.push_back(a[i]);
    }
    sort(zero.begin(), zero.end());
    sort(one.begin(), one.end());
    auto check = [&](int x) {
        int pos = lower_bound(zero.begin(), zero.end(), x) - zero.begin();
        int smaller = n / 2 - 1;
        int rem = smaller - pos;
        if(rem < 0)
            return false;
        int i = rem;
        int need = 0;
        while(i < one.size() && one[i] < x) {
            need += x - one[i];
            i++;
        }
        return need <= k;
    };
    int l = 1, r = 2e9, ans = -1;
    while(l <= r) {
        int mid = (l + r) / 2;
        if(check(mid)) {
            ans = mid;
            l = mid + 1;
        }
        else    r = mid - 1;
    }
    int ans2 = mx + ans;

    //cout << "ans2 = " << ans2 << '\n';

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