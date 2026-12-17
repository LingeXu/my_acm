#include <bits/stdc++.h>
using namespace std;
#define int long long
int n, x;
int compute(int x, int y) {
    return (x + y) * (y - x + 1) / 2;
}
void solve() {
    cin >> n >> x;
    vector<int> d(n + 1);
    for(int i = 1; i <= n; i++)
        cin >> d[i];
    vector<int> D(2 * n + 1);
    for(int i = 1; i <= 2 * n; i++) {
        if(i % n == 0)  D[i] = d[n];
        else    D[i] = d[i % n];
    }
    vector<int> P(2 * n + 1), PV(2 * n + 1);
    for(int i = 1; i <= 2 * n; i++) {
        P[i] = P[i - 1] + D[i];
        PV[i] = PV[i - 1] + compute(1, D[i]);
    }

    /*for(int i = 1; i <= 2 * n; i++)
        cout << "P[i] = " << P[i] << ", PV[i] = " << PV[i] << '\n';*/

    int ans = 0;
    for(int i = n + 1; i <= 2 * n; i++) {
        int pos = upper_bound(P.begin(), P.end(), P[i] - x) - P.begin();

        //cout << "pos = " << pos << '\n';

        int cand = PV[i] - PV[pos];
        int rem = x - (P[i] - P[pos]);
        cand += compute(D[pos] - rem + 1, D[pos]);
        ans = max(ans, cand);
    }
    cout << ans << '\n';
    return;
}
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    //cin >> t;
    //while(t--)  
    solve();
    return 0;
}