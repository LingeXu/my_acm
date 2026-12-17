#include <bits/stdc++.h>
using namespace std;
int t, n, k;
void solve() {
    cin >> n >> k;
    vector<int> lim(k);
    for(int &x : lim)
        cin >> x;
    vector<int> cnt(k + 2);
    map< int, vector<int> > mp;
    for(int i = 1; i <= n; i++) {
        int x;
        cin >> x;
        cnt[x]++;
        mp[x].push_back(i);
    }
    int ans = 0;
    vector<int> out;
    for(int i = k; i >= 1; i--) {
        ans += cnt[i] * (k + 1 - i);
 
        for(int m : mp[i]) 
            for(int j = 1; j <= k + 1 - i; j++)
                out.push_back(m);
        
    }
    cout << ans << '\n';
    for(int num : out)
        cout << num << ' ';
    cout << '\n';
    return;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> t;
    while(t--)  solve();
    return 0;
}