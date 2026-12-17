#include <bits/stdc++.h>
using namespace std;
int t;
void solve() {
    vector<int> a(3);
    for(int i = 0; i < 3; i++)
        cin >> a[i];
    sort(a.begin(), a.end());
    if(a[1] - a[0] == 1 && a[2] - a[1] == 1)    cout << "YES\n";
    else    cout << "NO\n";
    return;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> t;
    while(t--)  solve();
    return 0;
}