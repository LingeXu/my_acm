#include <bits/stdc++.h>
using namespace std;
int t, n;
void solve() {
    cin >> n;
    int sum = 0, mx = -1;
    for(int i = 0; i < n; i++) {
        int x;
        cin >> x;
        mx = max(mx, x);
        sum += x;
    }
    if(mx > sum - mx) {
        cout << "T\n";
        return;
    }
    else {
        int diff = sum - 2 * mx;
        if(diff & 1)    cout << "T\n";
        else    cout << "HL\n";
    }
    return;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> t;
    while(t--)  solve();
    return 0;
}