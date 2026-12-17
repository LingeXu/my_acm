#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n;
    string s;
    cin >> n >> s;
    vector<int> cnt(n + 1, 0);
    for(int i = 1; i <= n; i++)
        cnt[i] = cnt[i - 1] + (s[i - 1] == '1');
    int ans = n;
    for(int i = 0; i + cnt[n] - 1 < n; i++) {
        int l = i, r = i + cnt[n] - 1;
        ans = min(ans, cnt[n] - (cnt[r + 1] - cnt[l]));
    }
    cout << ans << '\n';
}