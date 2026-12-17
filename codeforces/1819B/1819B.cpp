#include <bits/stdc++.h>
using namespace std;
#define int long long
int t, n;
vector< pair<int, int> > rec;
bool check(int h, int w) {
    sort(rec.begin(), rec.end());
    multiset< pair<int, int> > by_h(rec.begin(), rec.end());
    vector< pair<int, int> > rec_r;
    for(auto &[x, y] : rec)
        rec_r.push_back(make_pair(y, x));
    sort(rec_r.begin(), rec_r.end());
    multiset< pair<int, int> > by_w(rec_r.begin(), rec_r.end());
    while((int)by_h.size() > 1) {
        auto it1 = by_h.lower_bound(make_pair(h, LLONG_MIN));
        if(it1 != by_h.end() && it1->first == h) {
            auto it2 = by_w.find(make_pair(it1->second, it1->first));
            w -= it1->second;
            by_h.erase(it1);
            by_w.erase(it2);
            continue;
        }
        auto it3 = by_w.lower_bound(make_pair(w, LLONG_MIN));
        if(it3 != by_w.end() && it3->first == w) {
            auto it4 = by_h.find(make_pair(it3->second, it3->first));
            h -= it3->second;
            by_w.erase(it3);
            by_h.erase(it4);
            continue;
        }
        return false;
    }
    return (by_h.begin()->first == h && by_h.begin()->second == w);
}
void solve() {
    cin >> n;
    rec.resize(n);
    int mx_x = 0, mx_y = 0, s = 0;
    for(auto &[x, y] : rec) {
        cin >> x >> y;
        s += x * y;
        mx_x = max(mx_x, x);
        mx_y = max(mx_y, y);
    }
    int h, w;
    vector< pair<int, int> > ans;
    if(s % mx_x == 0) {
        h = mx_x;
        w = s / mx_x;
        if(check(h, w))
            ans.push_back(make_pair(h, w));
    }
    if(s % mx_y == 0) {
        h = s / mx_y;
        w = mx_y;
        if(check(h, w))
            ans.push_back(make_pair(h, w));
    }
    sort(ans.begin(), ans.end());
    ans.erase(unique(ans.begin(), ans.end()), ans.end());
    cout << (int)ans.size() << '\n';
    for(auto &[h, w] : ans)
        cout << h << ' ' << w << '\n';
    return;
}
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> t;
    while(t--)  solve();
    return 0;
}