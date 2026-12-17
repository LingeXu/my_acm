#include <bits/stdc++.h>
using namespace std;
int t, n;
void solve() {
    cin >> n;
    vector<int> a(n), d(n), P(n);
    for(int &x : a)
        cin >> x;
    for(int i = 1; i < n; i++) {
        d[i] = a[i] - a[i - 1];
        P[i] = P[max(0, i - 2)] + d[i];
    }
    int ans = 0;
    for(int i = 1; 2 * i - 1 < n; i++) {
        int l = 2 * i - 1, r = 2 * i;
        if(P[l] - P[l - 1] <= 0) {
            ans += l - 1;
            break;
        }
        if(r == n)  continue;
        if(P[r - 1] - P[r] <= 0) {
            ans += r - 1;
            break;
        }
    }
    cout << ans << '\n';
    return;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> t;
    while(t--)  solve();
    return 0;
}