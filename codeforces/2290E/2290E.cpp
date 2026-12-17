#include <bits/stdc++.h>
using namespace std;
int t, n, k;
void solve() {
    cin >> n >> k;
    int sum = 0;
    for(int i = 0; i < n; i++) {
        int x;
        cin >> x;
        if(i % (k + 1) == 0)
            sum += x;
    }
    if(sum & 1)
        cout << "Alice\n";
    else    cout << "Bob\n";
    return;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> t;
    while(t--)  solve();
    return 0;
}