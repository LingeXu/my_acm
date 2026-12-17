#include <bits/stdc++.h>
using namespace std;
int t, n, x;
void solve() {
    cin >> n >> x;
    vector<int> a(n);
    for(int &x : a)
        cin >> x;
    int idx = n;
    for(int i = 0; i < n; i++) {
        if(a[i] >= x) {
            idx = i;
            break;
        }
    }
    int mx = -1;
    vector<int> ans(n + 1);
    for(int i = 0; i < n; i++) {
        mx = max(mx, a[i]);
        ans[i + 1] = ans[i] + mx;
    }
    mx = -1;
    for(int i = 0; i < n; i++) {
        mx = max(mx, a[i]);
        if(i < idx) {
            cout << (i + 2) * x << ' ';
            continue;
        }
        cout << max(ans[i + 1] + mx, ans[i + 1] - ans[idx] + (idx + 1) * x) << ' '; 
    }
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