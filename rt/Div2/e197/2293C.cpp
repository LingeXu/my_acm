#include <bits/stdc++.h>
using namespace std;
#define int long long
int t, n;
void solve() {
    cin >> n;
    vector<int> a(n);
    for(int &x : a)
        cin >> x;
    map<int, vector<int>> mp;
    int l = 0, ans = 0;
    for(int i = 0; i < n; i++) {
        if(i == 0) {
            mp[a[i]].push_back(i);
            continue;
        }
        int pre = a[i - 1];
        auto it = mp.find(pre);
        const vector<int> &vec = it->second;
        int cur = l;
        if((int)vec.size() >= 2) {
            auto it1 = vec.end();
            it1--;
            it1--;
            cur = *it1;
        }    
        l = max(l, cur);
        mp[a[i]].push_back(i);
        int pos = lower_bound(mp[a[i]].begin(), mp[a[i]].end(), l) - mp[a[i]].begin();
        ans += max(0LL, (int)mp[a[i]].size() - pos - 1);
        //cout << "i = " << i << ", l = " << l << '\n';
    }
    cout << ans << '\n';
    return;
}
signed main() {
    cin >> t;
    while(t--)  solve();
    return 0;
}