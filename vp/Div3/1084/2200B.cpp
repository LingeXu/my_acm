#include <bits/stdc++.h>
using namespace std;
int t, n;
void solve() {
    cin >> n;
    vector<int> a(n);
    for(int i = 0; i < n; i++)
        cin >> a[i];
    bool ok = true;
    for(int i = 0; i < n - 1; i++) {
        if(a[i] > a[i + 1]) {
            ok = false;
            break;
        }
    }
    if(ok) {
        cout << n << '\n';
        return;
    }
    cout << 1 << '\n';
    return;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> t;
    while(t--)  solve();
    return 0;
}