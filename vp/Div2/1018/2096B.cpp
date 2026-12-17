#include <bits/stdc++.h>
using namespace std;
#define int long long 
int t, n, k;
void solve() {
    cin >> n >> k;
    int ans = 0;
    vector<int> a(n), b(n);
    for(int &x : a) 
        cin >> x;
    for(int &x : b) 
        cin >> x;  
    vector<int> o;
    for(int i = 0; i < n; i++) {
        ans += max(a[i], b[i]);
        o.push_back(min(a[i], b[i]));
    }
    sort(o.begin(), o.end(), [](int &x, int &y){return x > y;});
    for(int i = 0; i <= k - 2; i++)
        ans += o[i];
    cout << ans + 1 << '\n';
}
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> t;
    while(t--)  solve();
    return 0;
}