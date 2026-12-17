#include <bits/stdc++.h>
using namespace std;
#define int long long
int t, n, k, p;
void solve() {
    cin >> n >> k >> p;
    vector<int> a(n);
    for(int &x : a)
        cin >> x;
    sort(a.begin(), a.end());
    int ans = 0;
    for(int i = 0; i < n; ) {
        int j = i, sum = 0;
        while(j < n && j < i + k) {
            sum += a[j];
            j++;
        }
        if(j - i != k)  ans += sum;
        else    ans += max(sum, p);
        i = j;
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