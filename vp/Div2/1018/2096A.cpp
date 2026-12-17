#include <bits/stdc++.h>
using namespace std;
int t, n;
string s;
void solve() {
    cin >> n >> s;
    int l = 1, r = n;
    vector<int> ans, cnt(n + 1);
    for(int i = n - 2; i >= 0; i--) {
        if(s[i] == '<') {
            ans.push_back(l);
            cnt[l]++;
            l++;
        }
        else {
            ans.push_back(r);
            cnt[r]++;
            r--;
        }
    }
    int idx = -1;
    for(int i = 1; i <= n; i++) {
        if(cnt[i] == 0) {
            idx = i;
            break;
        }
    }
    cout << idx << ' ';
    reverse(ans.begin(), ans.end());
    for(int i : ans)
        cout << i << ' ';
    cout << '\n';
    return;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> t;
    while(t--)  solve();
    return 0;
}