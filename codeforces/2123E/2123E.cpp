#include <bits/stdc++.h>
using namespace std;
#define int long long
int t, n;
int mex(vector<int> &a) {
    int res = 0;
    for(int i = 0; i < n; i++) {
        if(a[i] == res) {
            res++;
            continue;
        }
        if(a[i] > res)  return res;
        if(a[i] < res)  continue;
    }
    return res;
}
void solve() {
    cin >> n;
    vector<int> a(n), cnt(n + 1);
    for(int &x : a) {
        cin >> x;
        cnt[x]++;
    }
    sort(a.begin(), a.end());
    int m = mex(a);

    //cout << "m = " << m << '\n';

    vector<int> lo(m + 1), hi(m + 1);
    for(int i = 0; i <= m; i++) {
        lo[i] = cnt[i];
        hi[i] = n - i;
    }
    vector<int> diff(n + 2);
    for(int i = 0; i <= m; i++) {
        int l = lo[i], h = hi[i];
        diff[l]++;
        diff[h + 1]--;
    }
    int cur = 0;
    for(int i = 0; i <= n; i++) {
        cout << cur + diff[i] << ' ';
        cur += diff[i];
    }
    cout << '\n';
    return;
}
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> t;
    while(t--)  solve();
    return 0;
}