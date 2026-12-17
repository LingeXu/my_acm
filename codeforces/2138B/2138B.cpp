#include <bits/stdc++.h>
using namespace std;
int t, n, q;
void solve() {
    cin >> n >> q;
    vector<int> a(n + 1);
    for(int i = 1; i <= n; i++)
        cin >> a[i];
    vector<int> L(n + 1, 0), R(n + 1, n + 1);
    stack<int> st;
    for(int i = 1; i <= n; i++) {
        while(!st.empty() && a[st.top()] > a[i]) {
            R[st.top()] = i;
            st.pop();
        }
        st.push(i);
    }
    while(!st.empty())  st.pop();
    for(int i = n; i >= 1; i--) {
        while(!st.empty() && a[st.top()] < a[i]) {
            L[st.top()] = i;
            st.pop();
        }
        st.push(i);
    }
    vector<int> ord(n);
    iota(ord.begin(), ord.end(), 1);
    auto cmp = [&](int x, int y) {
        return L[x] < L[y] || (L[x] == L[y] && x < y);
    };
    sort(ord.begin(), ord.end(), cmp);
    vector<int> suff(n + 2, n + 1);
    for(int i = n - 1; i >= 0; i--)
        suff[i + 1] = min(suff[i + 2], R[ord[i]]);
    vector<int> bad(n + 1);
    int j = 0;
    for(int i = 1; i <= n; i++) {
        while(j < n && L[ord[j]] < i)    j++;
        bad[i] = suff[j + 1];
    }
    for(int i = 0; i < q; i++) {
        int l, r;
        cin >> l >> r;
        if(r - l + 1 <= 2) {
            cout << "YES\n";
            continue;
        }
        if(bad[l] <= r) {
            cout << "NO\n";
            continue;
        }
        cout << "YES\n";
    }
    return;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> t;
    while(t--)  solve();
    return 0;
}