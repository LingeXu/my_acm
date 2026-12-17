#include <bits/stdc++.h>
using namespace std;
int t, n;

void solve() {
    cin >> n;
    vector<int> a(2 * n);
    for(int &x : a)
        cin >> x;
    vector<int> zero;
    for(int i = 0; i < 2 * n; i++)
        if(a[i] == 0)
            zero.push_back(i);
    int ans = 0;
    vector<char> ok(n + 2, 0);
    bool has = true;
    for(int i = zero[0]; i <= zero[1] - (i - zero[0]); i++) {
        if(a[i] != a[zero[1] - (i - zero[0])]) {
            has = false;
            break;
        }
        ok[a[i]] = 1;
    }
    if(has) {
        int l = zero[0], r = zero[1];
        while(l >= 0 && r < 2 * n && a[l] == a[r]) {
            ok[a[l]] = 1;
            l--;
            r++;
        }
        for(int i = 0; i < n + 2; i++) {
            if(ok[i] == 0) {
                ans = i;
                break;
            }
        }
    }

    //cout << "ans = " << ans << '\n';

    auto get_ans = [&](int x) {
        int l = x, r = x;
        vector<char> ok(n + 2, 0);
        while(l >= 0 && r < 2 * n && a[l] == a[r]) {
            ok[a[l]] = 1;
            l--;
            r++;
        }
        for(int i = 0; i < n + 2; i++)
            if(ok[i] == 0)
                return i;
    };
    for(int i = 0; i < 2; i++)
        ans = max(ans, get_ans(zero[i]));
    cout << ans << '\n';
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> t;
    while(t--)  solve();
    return 0;
}