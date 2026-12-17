#include <bits/stdc++.h>
using namespace std;
#define int long long
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n;
    cin >> n;
    int cur = 0;
    vector<int> cnt(21);
    for(int i = 0; i < n; i++) {
        int x;
        cin >> x;
        cur ^= x;
        for(int j = 0; j < 21; j++) {
            int bit = (cur >> j) & 1;
            cnt[j] += bit;
        }
    }
    int ans = 0;
    for(int i = 0; i < 21; i++) 
        ans += cnt[i] * (n + 1 - cnt[i]) * (1LL << i);
    cout << ans;
    return 0;
}