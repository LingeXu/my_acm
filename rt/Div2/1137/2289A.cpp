#include <bits/stdc++.h>
using namespace std;
#define int long long
int t, n;
void solve() {
    cin >> n;
    if(n % 2 == 0 && (n / 2 ) % 2 == 1) {
        cout << "No\n";
    }
    else    cout << "Yes\n";
    return;
}
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> t;
    while(t--)   solve();
    return 0;
}