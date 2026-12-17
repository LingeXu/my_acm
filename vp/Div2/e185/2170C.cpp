#include <bits/stdc++.h>
using namespace std;
#define int long long
int t, n, k;
void solve() {
    cin >> n >> k;
    vector<int> a(n), b(n);
    for(int &x : a)
        cin >> x;
    for(int &x : b)
        cin >> x;
    sort(a.begin(), a.end());
    sort(b.begin(), b.end(), [](int &x, int &y){return x > y;});
    int i = 0, j = 0, ans = 0;
    while(i < n && j < n) {
        int u = a[i], v = b[j];
        if(u * (v + 1) + v <= k){
            ans++;
            i++;
            j++;
            continue;
        }
        j++;
    }
    cout << ans << '\n';
}
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> t;
    while(t--)  solve();
    return 0;
}