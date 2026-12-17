#include <bits/stdc++.h>
using namespace std;
#define int long long
int t, n;
int cnt(vector<int> &a) {
    int n = a.size();
    if(n <= 1)  return 0;
    int mid = n / 2;
    vector<int> b(a.begin(), a.begin() + mid);
    vector<int> c(a.begin() + mid, a.end());
    int res = cnt(b) + cnt(c);
    int i = 0, j = 0;
    while(i < (int)b.size() && j < (int)c.size()) {
        if(b[i] > c[j]) {
            res +=  (int)b.size() - i;
            j++;     
        }
        else    i++;
    }
    sort(a.begin(), a.end());
    return res;
}
void solve() {
    cin >> n;
    vector<int> pref_sum;
    int cur = 0;
    bool ok = true;
    for(int i = 0; i < n; i++) {
        int x;
        cin >> x;
        cur += x;
        if(cur < 0)
            ok = false;
        pref_sum.push_back(cur);
    }
    if(!ok) {
        cout << -1 << '\n';
        return;
    }
    cout << cnt(pref_sum) << '\n';
    return;
}
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> t;
    while(t--)  solve();
    return 0;
}