#include <bits/stdc++.h>
using namespace std;
#define int long long
int t, n, k;
void solve() {
    cin >> n >> k;
    vector<int> a(n + 1);
    for(int i = 1; i <= n; i++)
        cin >> a[i];
    vector<int> T(n + 1), P(n + 1);
    for(int i = 1; i <= n; i++) {
        T[i] = a[i] - i * k;
        P[i] = P[i - 1] + T[i];
    }
    for(int i = 1; i <= n; i++) {
        if(a[i + 1] - a[i - 1] <= k || i == 1 || i == n) {
            cout << 0 << ' ';
            continue;
        }
        int mov = a[i + 1] - a[i - 1] - k;

        //cout << "mov = " << mov << '\n';

        int pos = lower_bound(T.begin(), T.end(), T[i + 1] - mov, greater<int>{}) - T.begin() - 1;

        //cout << "pos = " << pos << '\n';

        cout << P[pos] - P[i] - (T[i + 1] - mov) * (pos - i) << ' ';
    }
    cout << '\n';
    return;
}
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> t;
    while(t--)  solve();
    return 0;
}