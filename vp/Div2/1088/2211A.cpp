#include <bits/stdc++.h>
using namespace std;
int t, n;
void solve() {
    cin >> n;
    for(int i  =0 ;i < n; i++){
        int x;
        cin >> x;
    }
    if(n == 1) {
        cout << 1 << '\n';
        return;
    }
    for(int i = 1; i <= n; i++)
        cout << 2 << ' ';
    cout << '\n';
}
int main() {
    cin >> t;
    while(t--)  solve();
    return 0;
}