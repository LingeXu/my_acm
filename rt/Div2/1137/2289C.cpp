#include <bits/stdc++.h>
using namespace std;
#define int long long
int t, n;
void solve() {
    cin >> n;
    vector<int> a(n);
    for(int &x : a)
        cin >> x;
    stack<int> st1;
    vector<int> nxt(n, n);
    for(int i = 0; i < n; i++) {
        while(!st1.empty() && a[st1.top()] > a[i]) {
            nxt[st1.top()] = i;
            st1.pop();
        }
        st1.push(i);
    }
    stack<int> st2;
    vector<int> pre(n, -1);
    for(int i = n - 1; i >= 0; i--) {
        while(!st2.empty() && a[st2.top()] > a[i]) {
            pre[st2.top()] = i;
            st2.pop();
        }
        st2.push(i);
    }
    int ans = 0;
    for(int i = 0; i < n; i++) {
        int l = i - pre[i];
        int r = nxt[i] - i;
        if(min(l, r) > 1)   ans += 2;
        else    ans += l + r - 1;
    }
    cout << ans << '\n';
    return;
}
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> t;
    while(t--)  solve();
    return 0;
}