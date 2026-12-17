#include <bits/stdc++.h>
using namespace std;
int tt, n, k;
string s, t;
void solve() {
    cin >> n >> k >> s >> t;
    vector< vector<int> > pos(26, vector<int>());
    for(int i = 0; i < n; i++)
        pos[s[i] - 'a'].push_back(i);
    vector<int> g(n), far(n);
    int hi = n - 1;
    for(int i = n - 1; i >= 0; i--) {
        hi = min(hi, i);
        auto it = upper_bound(pos[t[i] - 'a'].begin(), pos[t[i] - 'a'].end(), hi);
        if(it == pos[t[i] - 'a'].begin()) {
            cout << -1 << '\n';
            return;
        }
        it--;
        g[i] = *it;
        far[*it] = max(far[*it], i);
        hi = g[i];
    }
    int ans = 0;
    for(int i = 0; i < n; i++)
        ans = max(ans, far[i] - i);
    if(ans > k) {
        cout << -1 << '\n';
        return;
    }
    cout << ans << '\n';
    string cur = s;
    for(int i = 1; i <= ans; i++) {
        vector<int> nfar = far;
        string ncur = cur;
        for(int j = 1; j < n; j++) {
            if(far[j - 1] >= j) {
                ncur[j] = cur[j - 1];
                nfar[j] = far[j - 1];
            }
        }
        cur = ncur;
        far = nfar;
        cout << cur << '\n';
    }
    return;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> tt;
    while(tt--)  solve();
    return 0;
}