#include <bits/stdc++.h>
using namespace std;
#define int long long
int t, n;
void solve() {
    cin >> n;
    vector<int> a(n), b(n);
    for(int &x : a)
        cin >> x;
    for(int &x : b)
        cin >> x; 
    vector<int> pre(n, -1);
    stack<int> st;
    for(int i = n - 1; i >= 0; i--) {
        while(!st.empty() && a[st.top()] <= a[i]) {
            pre[st.top()] = i;
            st.pop();
        }
        st.push(i);
    }

    /*for(int i = 0; i < n; i++)
        cout << pre[i] << ' ';
    cout << '\n';*/
    vector< vector<int> > up(n + 1, vector<int>(20));
    for(int i = 0; i < n; i++)
        up[i][0] = pre[i];
    for(int i = 1; i < 20; i++) {
        for(int j = 0; j < n; j++) {
            if(up[j][i - 1] == -1)  up[j][i] = -1;
            else    up[j][i] = up[up[j][i - 1]][i - 1];
        }
    }
    int ans = 0;
    for(int i = 0; i < n; i++) {
        if(pre[i] == -1) {
            if(a[i] != b[i])    continue;
            ans += (i + 1) * (n - i);
        }
        else {
            if(a[i] == b[i])    ans += (i - pre[i]) * (n - i);
            int cur = pre[i];
            if(a[cur] < b[i]) {
                for(int j = 19; j >= 0; j--) 
                    if(up[cur][j] != -1 && a[up[cur][j]] < b[i])
                        cur = up[cur][j];
                cur = up[cur][0];
            }
            ans += (cur + 1) * (n - i);
        }

        //cout << "i = " << i << ", ans = " << ans << '\n';

    }
    cout << ans << '\n';
}
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> t;
    while(t--)  solve();
    return 0;
}