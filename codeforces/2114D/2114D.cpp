#include <bits/stdc++.h>
using namespace std;
#define int long long
int t, n;
void solve() {
    cin >> n;
    vector< pair<int, int> > rec;
    int id1, id2, id3, id4;
    int minx = LLONG_MAX, maxx = LLONG_MIN, miny = LLONG_MAX, maxy = LLONG_MIN;
    for(int i = 0; i < n; i++) {
        int x, y;
        cin >> x >> y;
        rec.push_back(make_pair(x, y));
        if(x < minx) {
            id1 = i;
            minx = x;
        }
        if(x > maxx) {
            id2 = i;
            maxx = x;
        }
        if(y < miny) {
            id3 = i;
            miny = y;
        }
        if(y > maxy) {
            id4 = i;
            maxy = y;
        }
    }
    if(n == 1) {
        cout << 1 << '\n';
        return;
    }
    set<int> s = {id1, id2, id3, id4};
    int ans = LLONG_MAX;
    for(int id : s) {
        int area;
        int lx = LLONG_MAX, rx = LLONG_MIN, ly = LLONG_MAX, ry = LLONG_MIN;
        for(int i = 0; i < n; i++) {
            if(i == id)
                continue;
            lx = min(lx, rec[i].first);
            rx = max(rx, rec[i].first);
            ly = min(ly, rec[i].second);
            ry = max(ry, rec[i].second);
        }
        int dx = rx - lx + 1;
        int dy = ry - ly + 1;
        area = dx * dy;
        if(dx * dy < n)
            area = min((dx + 1) * dy, dx * (dy + 1));
        ans = min(ans, area);
    }
    cout << ans << '\n';
}
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> t;
    while(t--)  solve();
    return 0;
}