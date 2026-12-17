#include <bits/stdc++.h>
using namespace std;
int t, n, q;
void solve() {
    cin >> n >> q;
    vector<int> a(n + 1), pos(n + 1);
    for(int i = 1; i <= n; i++) {
        cin >> a[i];
        pos[a[i]] = i;
    }
    while(q--) {
        int l, r, k;
        cin >> l >> r >> k;
        if(pos[k] < l || pos[k] > r) {
            cout << -1 << ' ';
            continue;
        }
        vector<int> big, small;
        while(l <= r) {
            int mid = (l + r) / 2;
            if(mid > pos[k]) {
                big.push_back(mid);
                r = mid - 1;
            }
            else if(mid < pos[k]) {
                small.push_back(mid);
                l = mid + 1;
            }
            else    break;
        }
        if((int)big.size() > n - k || (int)small.size() >= k) {
            cout << -1 << ' ';
            continue;
        }
        int b_s = 0, s_b = 0;
        for(int i : big)
            if(a[i] < k)
                b_s++;
        for(int i : small)
            if(a[i] > k)
                s_b++;
        cout << 2 * max(b_s, s_b) << ' ';
    }
    cout << '\n';
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> t;
    while(t--)  solve();
    return 0;
}