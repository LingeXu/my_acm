#include <bits/stdc++.h>
using namespace std;
int t, n;
struct inf {
    int idx, l, r;
};
struct SegTree {
    int sz;
    vector<int> t;
    SegTree(int n) {
        sz = 1;
        while(sz < n)   sz <<= 1;
        t.assign(2 * sz, -1);
    }
    void upd(int p, int v) {
        p += sz;
        t[p] = max(t[p], v);
        for(p >>= 1; p; p >>= 1)
            t[p] = max(t[2 * p], t[2 * p + 1]);
    }
    int query(int l, int r) {
        l += sz;
        r += sz;
        int res = -1;
        while(l < r) {
            if(l & 1)   res = max(res, t[l++]);
            if(r & 1)   res = max(res, t[--r]);
            l >>= 1;
            r >>= 1;
        }
        return res;
    }
};
void solve() {
    cin >> n;
    vector<inf> a(n);
    vector<int> R;
    map< pair<int, int>, int > cnt;
    for(int i = 0; i < n; i++) {
        int l, r;
        cin >> l >> r;
        a[i].l = l;
        a[i].r = r;
        a[i].idx = i;
        R.push_back(r);
        cnt[make_pair(l, r)]++;
    }
    auto cmp = [&](const auto &p1, const auto &p2) {
        return (p1.l < p2.l) || (p1.l == p2.l && p1.r > p2.r);
    };
    sort(a.begin(), a.end(), cmp);
    vector<int> id(n);
    for(int i = 0; i < n; i++)
        id[a[i].idx] = i;
    sort(R.begin(), R.end());
    R.erase(unique(R.begin(), R.end()), R.end());
    map<int, int> rk;
    for(int i = 0; i < (int)R.size(); i++)
        rk[R[i]] = i;
    SegTree seg((int)rk.size());
    vector<int> ans;
    set<int> s;
    for(int i = 0; i < n; i++) {
        auto it = s.lower_bound(a[i].r);
        if(it != s.end()) {
            if(cnt[make_pair(a[i].l, a[i].r)] > 1)  ans.push_back(0);
            else    ans.push_back(a[i].l - seg.query(rk[a[i].r], (int)rk.size()) + *it - a[i].r);
        }   
        else    ans.push_back(0);
        s.insert(a[i].r);
        seg.upd(rk[a[i].r], a[i].l);
    }
    for(int i = 0; i < n; i++)
        cout << ans[id[i]] << '\n';
    return;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> t;
    while(t--)  solve();
    return 0;
}