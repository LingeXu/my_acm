#include <bits/stdc++.h>
using namespace std;
int t, n;
void solve() {
    cin >> n;
    vector<int> a(n);
    for(int &x : a)
        cin >> x;
    vector<int> ans(n), cnt(n + 1);
    for(int i = 0; i < n; i++) {
        int b = i - a[i];
        int pos = n - 1 - b;
        if(pos < 0 || pos >= n) {
            cout << -1 << '\n';
            return;
        }
        ans[pos] = i + 1;
    }
    for(int i : ans) {
        if(i == 0) {
            cout << -1 << '\n';
            return;
        }
    }
    for(int i : ans)
        cout << i << ' ';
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