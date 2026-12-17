#include <bits/stdc++.h>
using namespace std;
#define int long long
int t, n;
string a, b;
void solve() {
    cin >> n >> a >> b;
    vector<int> Pa(n + 1), Pb(n + 1);
    for(int i = 0; i < n; i++) {
        Pa[i + 1] = Pa[i] + (a[i] == '1');
        Pb[i + 1] = Pb[i] + (b[i] == '1');
    }
    vector<int> diff_a(n + 1), diff_b(n + 1);
    for(int i = 0; i < n; i++) {
        diff_a[i + 1] = Pa[i + 1] - (i + 1 - Pa[i + 1]);
        diff_b[i + 1] = Pb[i + 1] - (i + 1 - Pb[i + 1]);    
    }
    sort(diff_a.begin() + 1, diff_a.end());
    sort(diff_b.begin() + 1, diff_b.end());
    int j = n, ans = 0;
    for(int i = 1; i <= n; i++) {
        while(j >= 1 && diff_a[i] + diff_b[j] >= 0)
            j--;
        ans -= (n - 2 * j) * diff_a[i];
    }
    j = n;
    for(int i = 1; i <= n; i++) {
        while(j >= 1 && diff_b[i] + diff_a[j] >= 0)
            j--;
        ans -= (n - 2 * j) * diff_b[i];
    }
    ans = (ans + n * n * (n + 1)) / 2;;
    cout << ans << '\n';
}
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> t;
    while(t--)  solve();
    return 0;
}