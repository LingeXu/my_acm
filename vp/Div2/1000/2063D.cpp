#include <bits/stdc++.h>
using namespace std;
#define int long long
int t, n, m;
vector<int> pref_sum_a, pref_sum_b;
int f(int x, int k) {
    return pref_sum_a[x] + pref_sum_b[k - x];
}
void solve() {
    cin >> n >> m;
    vector<int> a(n), b(m);
    for(int i = 0; i < n; i++)
        cin >> a[i];
    sort(a.begin(), a.end());
    for(int i = 0; i < m; i++)
        cin >> b[i];
    sort(b.begin(), b.end());
    int k_max = min(min(n, m), (n + m) / 3);
    cout << k_max << '\n';
    pref_sum_a.assign(n / 2 + 1, 0);
    for(int i = 1; i <= n / 2; i++)
        pref_sum_a[i] = pref_sum_a[i - 1] + (a[n - i] - a[i - 1]);
    pref_sum_b.assign(m / 2 + 1, 0);
    for(int i = 1; i <= m / 2; i++)
        pref_sum_b[i] = pref_sum_b[i - 1] + (b[m - i] - b[i - 1]);

    /*for(int i : pref_sum_a)
        cout << i << ' ';
    cout << '\n';
    for(int i : pref_sum_b)
        cout << i << ' ';
    cout << '\n';*/

    //cout << f(1, 2) << '\n';

    for(int i = 1; i <= k_max; i++) {
        int l = max(0LL, 2 * i - m), r = min(i, n - i), ans = -1;

        //cout << "l = " << l << ", r = " << r << '\n';

        while(l <= r) {
            int mid = (l + r) / 2;
            if(mid + 1 > min(i, n - i) || f(mid, i) >= f(mid + 1, i)) {
                ans = mid;
                r = mid - 1;
            }
            else    l = mid + 1; 
        }
        cout << f(ans, i) << ' ';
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