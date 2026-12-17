#include <bits/stdc++.h>
using namespace std;
int t, n;
void solve() {
    cin >> n;
    int cnt = 0, mx = -1;
    for(int i = 0; i  <n ;i++) {
        int x;
        cin >> x;
        if(x > mx) {
            mx = x;
            cnt = 1;
        }
        else if(x == mx)    cnt++;
    }
    cout << cnt << '\n';
    return;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> t;
    while(t--)  solve();
    return 0;
}