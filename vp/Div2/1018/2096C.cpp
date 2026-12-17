#include <bits/stdc++.h>
using namespace std;
#define int long long
const int INF = (1LL << 62);
int t, n;
void solve() {
    cin >> n;
    vector< vector<int> > h(n, vector<int>(n));
    for(int i = 0; i < n; i++)
        for(int j = 0; j < n; j++)
            cin >> h[i][j];
    vector<int> a(n), b(n);
    for(int &x : a)
        cin >> x;
    for(int &x : b)
        cin >> x;
    vector<int> mask_r(n - 1, 15);
    for(int i = 0; i < n - 1; i++) {
        for(int j = 0; j < n; j++) {
            int diff = h[i][j] - h[i + 1][j];
            if(diff == -1)
                mask_r[i] &= ~(1 << 2);
            else if(diff == 0) {
                mask_r[i] &= ~(1 << 0);
                mask_r[i] &= ~(1 << 3);
            }
            else if(diff == 1)  mask_r[i] &= ~(1 << 1);
        }
    }
    int dp_r[2] = {0, a[0]};
    for(int i = 1; i < n; i++) {
        int ndp[2] = {INF, INF};
        for(int j = 0; j < 2; j++) {
            for(int k = 0; k < 2; k++) {
                int pos = j * 2 + k;
                int bit = (mask_r[i - 1] >> pos) & 1;
                if(bit == 0)    continue;
                int cost = ((k == 0) ? 0 : a[i]);
                ndp[k] = min(ndp[k], dp_r[j] + cost);
            }   
        }
        dp_r[0] = ndp[0];
        dp_r[1] = ndp[1];

        /*cout << "dp_r[0] = " << dp_r[0] << '\n';
        cout << "dp_r[1] = " << dp_r[1] << '\n';*/
    }

    //cout << min(dp_r[0], dp_r[1]) << '\n';

    vector<int> mask_c(n - 1, 15);
    for(int i = 0; i < n - 1; i++) {
        for(int j = 0; j < n; j++) {
            int diff = h[j][i] - h[j][i + 1];
            if(diff == -1)
                mask_c[i] &= ~(1 << 2);
            else if(diff == 0) {
                mask_c[i] &= ~(1 << 0);
                mask_c[i] &= ~(1 << 3);
            }
            else if(diff == 1)  mask_c[i] &= ~(1 << 1);
        }
    }
    int dp_c[2] = {0, b[0]};
    for(int i = 1; i < n; i++) {
        int ndp[2] = {INF, INF};
        for(int j = 0; j < 2; j++) {
            for(int k = 0; k < 2; k++) {
                int pos = j * 2 + k;
                int bit = (mask_c[i - 1] >> pos) & 1;
                if(bit == 0)    continue;
                int cost = ((k == 0) ? 0 : b[i]);
                ndp[k] = min(ndp[k], dp_c[j] + cost);
            }   
        }
        dp_c[0] = ndp[0];
        dp_c[1] = ndp[1];

        /*cout << "dp_c[0] = " << dp_c[0] << '\n';
        cout << "dp_c[1] = " << dp_c[1] << '\n';*/
    }

    //cout << min(dp_c[0], dp_c[1]) << '\n';

    if(min(dp_r[0], dp_r[1]) < INF && min(dp_c[0], dp_c[1]) < INF)
        cout << min(dp_r[0], dp_r[1]) + min(dp_c[0], dp_c[1]) << '\n';
    else    cout << -1 << '\n';
    return;
}
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> t;
    while(t--)  solve();
    return 0;
}