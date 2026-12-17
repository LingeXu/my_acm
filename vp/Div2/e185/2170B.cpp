#include <bits/stdc++.h>
using namespace std;
#define int long long
int t, n;
void solve() {
    cin >> n;
    vector<int> b(n);
    for(int &x : b) 
        cin >> x;
    sort(b.begin(), b.end());
    int sum = 0;
    int idx = -1;
    for(int i = 0; i < n; i++) {
        if(b[i] > 0) {
            idx = i;
            break;
        }
    }
    for(int x : b) {
        
        sum += max(x - 1, 0LL);
    }
    if(sum >= n) {
        cout << n - idx << '\n';
        return;
    }
    cout << n - idx - (n - sum) + 1 << '\n';
}
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> t;
    while(t--)  solve();
    return 0;
}