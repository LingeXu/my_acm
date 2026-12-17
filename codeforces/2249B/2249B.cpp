#include <bits/stdc++.h>
using namespace std;
#define int long long
const int MOD = 998244353;
int t, n;
void solve() {
    cin >> n;
    vector<int> a(n);
    bool has_ans = true;
    for(int i = 1; i < n; i++) {
        cin >> a[i];
        if(a[i] >= n || a[i] <= 0) 
            has_ans = false;
    }
    if(!has_ans) {
        cout << 0 << '\n';
        return;
    }
    int mx = -1;
    for(int i = 1; i <= n - 1; i++)
        mx = max(mx, a[i]);
    if(mx != n - 1) {
        cout << 0 << '\n';
        return;
    }
    int l, r;
    for(int i = 1; i <= n - 1; i++) {
        if(a[i] == mx) {
            l = i;
            break;
        }
    }
    for(int i = n - 1; i >= 1; i--) {
        if(a[i] == mx) {
            r = i;
            break;
        }
    }
    for(int i = 1; i < l; i++) {
        if(a[i] > a[i + 1]) {
            cout << 0 << '\n';
            return;
        }
    }
    for(int i = l; i <= r; i++) {
        if(a[i] != mx) {
            cout << 0 << '\n';
            return;
        }
    }
    for(int i = r + 1; i <= n - 1; i++) {
        if(a[i] > a[i - 1]) {
            cout << 0 << '\n';
            return;
        }
    }
    
    //cout << "l = " << l << ", r = " << r << '\n';

    int opt1 = l, ans1 = 1;
    vector<int> p1(n + 1, -1), cnt1(n + 1), bound1;
    p1[opt1] = n;
    cnt1[n] = 1;
    bool ok1 = true;
    for(int i = 1; i <= n - 1; i++) {
        if(i < opt1) {
            if(i == 1 || a[i] > a[i - 1]) {
                p1[i] = a[i];
                if(++cnt1[p1[i]] > 1) {
                    ok1 = false;
                    break;
                }
            }
            else    bound1.push_back(a[i]);
        }
        if(i > opt1) {
            if(i == n - 1 || a[i] > a[i + 1]) {
                p1[i] = a[i];
                if(++cnt1[p1[i]] > 1) {
                    ok1 = false;
                    break;
                }
            }
            else    bound1.push_back(a[i]);
        }
    }
    sort(bound1.begin(), bound1.end());
    cnt1[0] = 1;
    vector<int> pref1(n + 1);
    for(int i = 1; i <= n; i++) 
        pref1[i] = pref1[i - 1] + (cnt1[i - 1] == 0);
    int cur1 = 0;
    for(int i : bound1) {
        ans1 = ans1 * (pref1[i] - cur1) % MOD;
        ans1 = max(0LL, ans1);
        cur1++;
    }
    ans1 = (ok1 ? max(0LL, ans1) : 0);

    //cout << "ans1 = " << ans1 << '\n';

    int opt2 = r + 1, ans2 = 1;
    vector<int> p2(n + 1, -1), cnt2(n + 1), bound2;
    p2[opt2] = n;
    cnt2[n] = 1;
    bool ok2 = true;
    for(int i = 1; i <= n - 1; i++) {
        if(i < opt2) {
            if(i == 1 || a[i] > a[i - 1]) {
                p2[i] = a[i];
                if(++cnt2[p2[i]] > 1) {
                    ok2 = false;
                    break;
                }
            }
            else    bound2.push_back(a[i]);
        }
        if(i > opt2 - 1) {
            if(i == n - 1 || a[i] > a[i + 1]) {
                p2[i] = a[i];
                if(++cnt2[p2[i]] > 1) {
                    ok2 = false;
                    break;
                }
            }
            else    bound2.push_back(a[i]);
        }
    }
    sort(bound2.begin(), bound2.end());
    cnt2[0] = 1;
    vector<int> pref2(n + 1);
    for(int i = 1; i <= n; i++)
        pref2[i] = pref2[i - 1] + (cnt2[i - 1] == 0);
    int cur2 = 0;
    for(int i : bound2) {
        ans2 = ans2 * (pref2[i] - cur2) % MOD;
        ans2 = max(0LL, ans2);
        cur2++;
    }
    ans2 = (ok2 ? max(0LL, ans2) : 0);

    //cout << "ans2 = " << ans2 << '\n';

    cout << (ans1 + ans2) % MOD << '\n';
}
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> t;
    while(t--)  solve();
    return 0;
}