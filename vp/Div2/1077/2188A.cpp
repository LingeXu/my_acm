#include <bits/stdc++.h>
using namespace std;
int t, n;
void solve() {
    cin >> n;
    vector<int> a(n + 1);
    a[n] = 1;
    for(int i = n - 2; i >= 1; i -= 2)
        a[i] = 1 + (n - i) / 2;
    for(int i = n - 1; i >= 1; i -= 2)
        a[i] = n - (n - 1 - i) / 2;
    for(int i = 1; i <= n; i++)
        cout << a[i] << ' ';
    cout << '\n';
}
int main() {
    cin >> t;
    while(t--)  solve();
    return 0;
}