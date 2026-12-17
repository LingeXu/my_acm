#include <bits/stdc++.h>
using namespace std;
#define int long long
int t, n, m, k;
void solve() {
    cin >> n >> m >> k;
    vector<int> row, column;
    for(int i = 0; i < n; i++) {
        int x;
        cin >> x;
        row.push_back(x);
    }
    for(int i = 0; i < m; i++) {
        int y;
        cin >> y;
        column.push_back(y);
    }
    sort(row.begin(), row.end());
    sort(column.begin(), column.end());
    vector< pair<int, int> > rec_r, rec_c;
    for(int i = 0; i < k; i++) {
        int x, y;
        cin >> x >> y;
        auto it_r = lower_bound(row.begin(), row.end(), x), it_c = lower_bound(column.begin(), column.end(), y);
        if(*it_r == x && *it_c == y)    continue;
        if(*it_r == x) {
            rec_r.push_back(make_pair(it_r - row.begin(), it_c - column.begin()));
            continue;
        }
        if(*it_c == y) {
            rec_c.push_back(make_pair(it_r - row.begin(),it_c - column.begin()));
            continue;
        }
    }
    auto cmp = [&](const pair<int, int> &p1, const pair<int, int> &p2) {
        return p1.second < p2.second || (p1.second == p2.second && p1.first < p2.first);
    };
    sort(rec_r.begin(), rec_r.end(), cmp);
    sort(rec_c.begin(), rec_c.end());
    int ans = 0;
    int x = rec_r.size(), y = rec_c.size();

    /*for(auto &[x, y] : rec_r)
        cout << x << ' ' << y << '\n';
    for(auto &[x, y] : rec_c)
        cout << x << ' ' << y << '\n';  */
    for(int i = 0; i < x; ) {
        int j = i;
        while(j < x && rec_r[i].second == rec_r[j].second) 
            j++;
        int same = 1;
        for(int k = i + 1; k < j; k++) {
            if(rec_r[k] == rec_r[k - 1])
                same++;
            else {
                ans -= same * (same - 1) / 2;
                same = 1;
            }
        } 
        ans -= same * (same - 1) / 2;
        int cnt = j - i;
        ans += cnt * (cnt - 1) / 2;
        i = j;        
    }

    //cout << "ans = " << ans << '\n';

    for(int i = 0; i < y; ) {
        int j = i;
        while(j < y && rec_c[i].first == rec_c[j].first)
            j++;
        int same = 1;
        for(int k = i + 1; k < j; k++) {
            //cout << "k = "<< k << '\n';
            //cout << "j = " << j << '\n';
            if(rec_c[k] == rec_c[k - 1])
                same++;
            else {

                //cout << "same = " << same << '\n';

                ans -= same * (same - 1) / 2;
                same = 1;
            }
        } 
        ans -= same * (same - 1) / 2;
        int cnt = j - i;

        //cout << "cnt = " << cnt << '\n';

        ans += cnt * (cnt - 1) / 2;
        i = j;
    }
    //cout << rec_c[1].first << ' ' << rec_c[1].second << '\n';
    cout << ans << '\n';
    return;
}
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> t;
    while(t--)  solve();
    return 0;
}