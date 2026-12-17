#include <bits/stdc++.h>
using namespace std;
#define int long long
int t, n, m;
void solve() {
    cin >> n >> m;
    priority_queue<int, vector<int>, less<int>> a, b;
    for(int i = 0; i < n; i++) {
        int x;
        cin >> x;
        a.push(x);
    }
    for(int i = 0; i < m; i++) {
        int x;
        cin >> x;
        b.push(x);
    }
    int round = 0;
    while((int)a.size() > 0 && (int)b.size() > 0) {
        int x = a.top(), y = b.top();
        a.pop();
        b.pop();
        if(round % 2 == 0) {
            y -= min(x, y);
            a.push(x);
            if(y > 0)   b.push(y);
            round++;
        }
        else {
            x -= min(x, y);
            b.push(y);
            if(x > 0)   a.push(x);
            round++;
        }
    }
    if((int)a.size() == 0)  cout << "Bob\n";
    else    cout << "Alice\n";
    return;
}
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> t;
    while(t--)  solve();
    return 0;
}