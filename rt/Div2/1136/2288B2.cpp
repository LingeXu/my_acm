#include <bits/stdc++.h>
using namespace std;
int t, n;
void solve() {
    cin >> n;
    //cout << 3 * n << endl;
    for(int i = 1; i <= n; i++)
        cout << "+--";
    cout << endl;
    int resp;
    cin >> resp;
    cout << n + (resp + 2) / 3 << endl;
}
int main() {
    cin >> t;
    while(t--)  solve();
    return 0;
}