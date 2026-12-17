#include <bits/stdc++.h>
using namespace std;
#define int long long
int t, n;
void solve() {
    cin >> n;
    vector<int> a(n), b(n);
    for(int &x : a) 
        cin >> x;
    for(int &x : b) 
        cin >> x;    
    bool ok = true;
    int idx = -1, diff;
    for(int i = 0; i < n; i++) {
        if(a[i] < b[i]) {
            ok = false;
            idx = i;
            diff = b[i] - a[i];
            break;
        }
    }
    if(ok) {
        cout << "YES\n";
        return;
    }
    for(int i = 0; i < n; i++) {

        if(i == idx)    continue;
        else    a[i] -= diff;
    }
    for(int i = 0; i < n; i++) {
        if(i == idx)    continue;
        if(a[i] < b[i]) {
            cout << "NO\n";
            return;
        }
    }
    cout << "YES\n";
    return;
}
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> t;
    while(t--)  solve();
    return 0;
}