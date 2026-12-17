#include <bits/stdc++.h>
using namespace std;
#define int long long
int t, n;
int get_ans(int x) {
    if(x <= 0)  return 0;
    return x * (x - 1) / 2 + x;
}
void solve() {
    cin >> n;
    vector<int> a(n);
    for(int i = 0; i < n; i++) 
        cin >> a[i];
    vector<int> l(n, -1), pre(n, -1);
    stack<int> st;
    for(int i = n - 1; i >= 0; i--) {
        while(!st.empty() && a[st.top()] > a[i]) {
            pre[st.top()] = i;
            st.pop();
        }
        st.push(i);
    }
    for(int i = 0; i < n;) {
        l[i] = i;
        int j = i + 1;
        while(j < n && a[j] > a[i] && a[j] <= a[j - 1] + 1) {
            l[j] = i;
            j++;
        }
        i = j;
    }
    int ans = 0;
    for(int i = 0; i < n; i++) {
        int L;
        if(l[i] == i)   L = i + 1;
        else    L = i - pre[i];
        int R = n - i;
        ans += L * R;
        //cout << "L = " << L << ", R = " << R << '\n';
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