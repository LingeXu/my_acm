#include <bits/stdc++.h>
using namespace std;
#define int long long
int t, n;
void solve() {
    cin >> n;
    vector<int> a(n);
    for(int &x : a)
        cin >> x;
    vector<int> P(n);
    map<int, vector<int>> mp;
    for(int i = 1; i < n; i++) {
        P[i] = P[i - 1] + a[i - 1];
        mp[P[i]].push_back(i);
    }
    int sum = P[n - 1] + a[n - 1], ans = 0;
    for(int i = 1; i < n - 1; i++) {
        int x = P[i];
        if(x == -1) {
            if(sum == -1) {
                ans += n - 1 - i;
                continue;
            }
            else    continue;
        }
        if(x * (sum - x) % (x + 1) != 0)    continue;
        int y = x * (sum - x) / (x + 1) + x;
        auto it = mp.find(y);
        if(it == mp.end()) continue;
        const vector<int> &vec = it->second;  
        int pos = upper_bound(vec.begin(), vec.end(), i) - vec.begin();
        ans += ((int)vec.size() - pos);
    }
    cout << ans << '\n';
    return;
}
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> t;
    while(t--)  solve();
    return 0;
}