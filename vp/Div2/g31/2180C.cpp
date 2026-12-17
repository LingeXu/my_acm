#include <bits/stdc++.h>
using namespace std;
int t, n, m;
void solve() {
    cin >> n >> m;
    if(m % 2 == 1) {
        for(int i = 1; i <= m; i++)
            cout << n << ' ';
        cout << '\n';
        return;
    }
    vector<int> ans(m);
    int j = 0;
    for(int i = 31; i >= 0; i--) {
        int bit = (n >> i) & 1;
        if(bit == 1) {
            int idx = min(j, m - 1);
            for(int k = 0; k < m; k++)
                if(k != idx)
                    ans[k] |= (1 << i);
            j++;
        }
        else {
            for(int k = 0; k < min(m, j); k++) {    
                if(k == min(m, j) - 1) {
                    if(min(m, j) % 2 == 0)  ans[k] |= (1 << i);
                    continue;
                }
                ans[k] |= (1 << i);
            }
        }
    }
    for(int i = 0; i < m; i++)
        cout << ans[i] << ' ';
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