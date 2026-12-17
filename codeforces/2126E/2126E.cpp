#include <bits/stdc++.h>
using namespace std;
int t, n;
void solve() {
    cin >> n;
    vector<int> a(n), b(n);
    for(int &x : a)
        cin >> x;
    for(int &x : b)
        cin >> x;
    if(a[n - 1] != b[0]) {
        cout << "NO\n";
        return;
    }
    int GCD = a[n - 1];
    for(int i = 0; i < n - 1; i++) {
        if(gcd(a[i], b[i + 1]) != GCD) {
            cout << "NO\n";
            return;
        }
    }
    for(int i = 0; i < n - 1; i++) {
        if(a[i] % a[i + 1] != 0) {
            cout << "NO\n";
            return;
        }
    }
    for(int i = n - 1; i >= 1; i--) {
        if(b[i] % b[i - 1] != 0) {
            cout << "NO\n";
            return;
        }
    }
    cout << "YES\n";
    return;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> t;
    while(t--)  solve();
    return 0;
}