#include <bits/stdc++.h>
using namespace std;
#define int long long
int t, n, m;
void solve() {
    vector< pair<int, int> > rec;
    cin >> n;
    for(int i = 0; i < n; i++) {
        int x;
        cin >> x;
        rec.push_back(make_pair(x, 1));
    }
    cin >> m;
    for(int i = 0; i < m; i++) {
        int x;
        cin >> x;
        rec.push_back(make_pair(x, -1));
    }
    sort(rec.begin(), rec.end());
    int mx = 0, suf = 0, three1 = 0, three2 = 0, cur = 0;
    for(int i = rec.size() - 1; i >= 0; ) {
        int j = i;
        while(j >= 0 && rec[j].first == rec[i].first) {
            if(rec[j].second == 1)  cur++;
            suf += rec[j].second;
            j--;
        }
        if(suf >= mx) {
            mx = suf;
            three1 = cur;
            three2 = (int)rec.size() - 1 - j - three1;
        }
        i = j;
    }
    cout << 2 * n + three1 << ':' << 2 * m + three2 << '\n';
    return;
}
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    solve();
    return 0;
}