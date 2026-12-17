#include <bits/stdc++.h>
using namespace std;
const int MOD = 1e9 + 7;
int t, n;
void solve() {
    cin >> n;
    vector<int> a(n + 1);
    for(int i = 1; i <= n; i++) 
        cin >> a[i];
    vector< pair<int, int> > good, bad;
    for(int i = 1; i <= n; i++) {
        int mex = a[i];
        for(int j = 0; j < mex; j++)
            good.push_back(make_pair(i * j, min(n - 1, i * (j + 1) - 1)));
        if(i * mex > n - 1)
            continue;
        bad.push_back(make_pair(i * mex, min(n - 1, i * (mex + 1) - 1)));
    }
    auto cmp = [&](const pair<int, int> &p1, const pair<int, int> &p2) {
        return p1.first > p2.first || (p1.first == p2.first && p1.second < p2.second);
    };
    sort(good.begin(), good.end(), cmp);
    sort(bad.begin(), bad.end());
    vector< pair<int, int> > ngood, nbad;
    for(size_t i = 0; i < good.size(); ) {
        if(!ngood.empty() && good[i].second >= ngood.back().second) {
            i++;
            continue;
        }
        ngood.push_back(good[i]);
        size_t j = i;
        while(j < good.size() && good[i].first == good[j].first)    j++;
        i = j;
    }
    int l = 0, r = 0;
    for(size_t i = 0; i < bad.size(); i++) {
        if(i == 0) {
            l = bad[i].first;
            r = bad[i].second;
            continue;
        }
        if(bad[i].first > r) {
            nbad.push_back(make_pair(l, r));
            l = bad[i].first;
            r = bad[i].second;
            continue;
        }
        r = max(r, bad[i].second);
    }
    if(!bad.empty())    nbad.push_back(make_pair(l, r));

    /*for(auto &[l, r] : ngood)
        cout << "l = " << l << ", r = " << r << '\n';
    cout << '\n';
    for(auto &[l, r] : nbad)
        cout << "l = " << l << ", r = " << r << '\n';*/

    vector<int> ok(n, 1);
    for(auto &[l, r] : nbad)
        for(int i = l; i <= r; i++)
            ok[i] = 0;
    vector<int> dp(n);
    int ways = 1;
    int idx = 0;
    int cut = 0;
    int empty = 1;
    sort(ngood.begin(), ngood.end());
    for(int i = 0; i < n; i++) {
        if(ok[i]) {
            dp[i] = ways;
            ways = ways * 2 % MOD;
        }
        int L = -1;
        if(idx < (int)ngood.size() && i == ngood[idx].second) {
            L = max(L, ngood[idx].first);
            idx++;
        }
        if(L >= 0) {
            if(empty == 1) {
                ways = (ways - empty + MOD) % MOD;
                empty = 0;
            }
            for(int j = cut; j < L; j++)
                ways = (ways - dp[j] + MOD) % MOD;
            cut = max(cut, L);
        }
    }
    cout << ways << '\n';
    return;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> t;
    while(t--)  solve();
    return 0;
}