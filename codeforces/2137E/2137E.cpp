#include <bits/stdc++.h>
using namespace std;
#define int long long
int t, n, k;
int mex(vector<int> &a) {
    int res = 0;
    sort(a.begin(), a.end());
    for(int i = 0; i < n; i++) {
        if(a[i] < res)  continue;
        else if(a[i] == res) {
            res++;
            continue;
        }
        else    return res;
    }
    return res;
}
void solve() {
    cin >> n >> k;
    vector<int> a(n);
    for(int i = 0; i < n; i++)
        cin >> a[i];
    int ans_odd = 0, ans_even = 0;
    for(int i = 1; i <= 3; i++) {
        int m = mex(a);
        vector<int> cnt(m);
        for(int j = 0; j < n; j++)
            if(a[j] < m)
                cnt[a[j]]++;
        for(int j = 0; j < n; j++)
            if(!(a[j] < m && cnt[a[j]] == 1))
                a[j] = m;
        if(i == k) {
            int ans = 0;
            for(int j = 0; j < n; j++)
                ans += a[j];
            cout << ans << '\n';
            return;
        }
        if(i == 2) 
            for(int j = 0; j < n; j++)
                ans_even += a[j];
        
        if(i == 3) 
            for(int j = 0; j < n; j++)
                ans_odd += a[j];
    }
    int mx = -1, mx_cnt = 0;
    for(int i = 0; i < n; i++) {
        if(a[i] > mx) {
            mx = a[i];
            mx_cnt = 1;
        }
        else if(a[i] == mx)
            mx_cnt++;
    }
    if(mx_cnt == 1 || (k - 3) % 2 == 0) {
        cout << ans_odd << '\n';
        return;
    }
    else {
        cout << ans_even << '\n';
        return;
    }        
}
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> t;
    while(t--)  solve();
    return 0;
}