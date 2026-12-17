#include <bits/stdc++.h>
using namespace std;
#define int long long
int t, n;
void solve() {
    cin >> n;
    vector<int> two, three, other;
    for(int i = 0; i < n; i++) {
        int x;
        cin >> x;
        if(x % 6 == 0) {
            cout << x << ' ';
            continue;
        }
        if(x % 2 == 0)  two.push_back(x);
        else if(x % 3 == 0) three.push_back(x);
        else    other.push_back(x);
    }
    for(int i : two)
        cout << i << ' ';
    for(int i : other)
        cout << i << ' ';
    for(int i : three)
        cout << i << ' ';
    cout << '\n';
}
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> t;
    while(t--)  solve();
    return 0;
}