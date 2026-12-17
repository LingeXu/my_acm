#include <bits/stdc++.h>
using namespace std;
int t, n;
void solve() {
    cin >> n;
    vector<int> a(n);
    for(int &x : a)
        cin >> x;
    vector<int> pre(n), nxt(n);
    pre[0] = 1;
    for(int i = 1; i < n; i++) {
        if(a[i] < a[i - 1])
            pre[i] = 1;
        else    pre[i] = pre[i - 1] + 1;
    }
    nxt[n - 1] = 1;
    for(int i = n - 2; i >= 0; i--) {
        if(a[i] < a[i + 1])
            nxt[i] = 1;
        else    nxt[i] = nxt[i + 1] + 1;
    }
    int mx = 0;
    for(int i = 0; i < n; i++) {
        mx = max(mx, pre[i]);
        mx = max(mx, nxt[i]);
    }
    if(mx % 2 == 0) {
        cout << 0 << '\n';
        return;
    }
    vector<int> pos;
    for(int i = 0; i < n; i++) 
        if(pre[i] == mx || nxt[i] == mx)
            pos.push_back(i);
    if((int)pos.size() > 1) {
        cout << 0 << '\n';
        return;
    }
    if(pre[pos[0]] == nxt[pos[0]])  cout << 1 << '\n';
    else    cout << 0 << '\n';
    return;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    //cin >> t;
    //while(t--)  
    solve();
    return 0;
}