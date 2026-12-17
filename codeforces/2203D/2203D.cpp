#include <bits/stdc++.h>
using namespace std;
#define int long long
int t, n, m;
void solve() {
    cin >> n >> m;
    map<int, int> mp;
    vector<int> cnt(n + m + 1);
    for(int i = 0; i < n; i++) {
        int x;
        cin >> x;
        mp[x]++;
    }
    for(auto &[v, c] : mp) 
        for(int i = 1; i * v <= n + m; i++)
            cnt[i * v] += c;
    int A = 0, B = 0;
    for(int i = 0; i < m; i++) {
        int x;
        cin >> x;
        if(cnt[x] == n)
            A++;
        if(cnt[x] == 0)
            B++;
    }
    int rem = m - A - B;
    if(rem & 1)
        A++;
    cout << ((A > B) ? "Alice" : "Bob") << '\n';
    return;
}
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> t;
    while(t--)  solve();
    return 0;
}