#include <bits/stdc++.h>
using namespace std;
#define int long long
int t, n;
void solve() {
    cin >> n;
    vector<int> a(n);
    int sum = 0, mx = 0;
    vector<int> diff(n + 2), h(n + 1);
    for(int &x : a) {
        cin >> x;
        diff[x + 1]--;
        sum += x;
        mx = max(mx, x);
    }
    if(a[n - 1] == 0) {
        cout << sum << '\n';
        return;
    }
    if(a[n - 1] == 1) {
        cout << sum - 1 << '\n';
        return;
    }
    vector<int> nxt(n, n), pre(n, -1);
    stack<int> st;
    for(int i = 0; i < n; i++) {
        while(!st.empty() && a[st.top()] > a[i]) {
            nxt[st.top()] = i;
            st.pop();
        }
        st.push(i);
    }
    while(!st.empty())  st.pop();
    for(int i = n - 1; i >= 0; i--) {
        while(!st.empty() && a[st.top()] > a[i]) {
            pre[st.top()] = i;
            st.pop();
        }
        st.push(i);
    }
    h[1] = n;
    for(int i = 2; i <= n; i++)
        h[i] = h[i - 1] + diff[i];
    int ans = 0;
    int j = n - 1;
    for(int i = mx; i >= 2; i--) {
        while(j >= 0 && a[j] >= i) 
            j--;
        ans += h[i] - (n - 1 - j);

        //cout << "i = " << i << ", j = " << j << '\n';
        //cout << "h[i] = " << h[i] << '\n';
        //cout << "ans = " << ans << '\n';

    }

    //cout << "ans = " << ans << '\n';

    int res = ans;
    for(int i = 0; i < n; i++) 
        if(nxt[i] == n)
            res = max(res, ans + i - pre[i] - 1);
    cout << res << '\n';
    return;
}
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> t;
    while(t--)  solve();
    return 0;
}