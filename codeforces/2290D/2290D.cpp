#include <bits/stdc++.h>
using namespace std;
int t, n;
string s;
void solve() {
    cin >> n >> s;
    vector< pair<int, int> > rec;
    for(int i = 0; i < n / 2; i++) {
        if(s[i] == s[n - 1 - i])    continue;
        else {
            int d1 = s[i] - 'a', d2 = s[n - 1 - i] - 'a';
            rec.push_back(make_pair(max(d1, d2), min(d1, d2)));
        }
    }
    auto cmp = [](const pair<int, int> &x, const pair<int, int> &y) {
        return (x.first > y.first) || (x.first == y.first && x.second < y.second);
    };
    sort(rec.begin(), rec.end(), cmp);

    /*for(auto &e : rec)
        cout << e.first << ' ' << e.second << '\n';*/
    
    int sz = rec.size(), pre = 26, ans = 0;
    for(int i = 0; i < sz; ) {
        ans += min(pre, rec[i].first) - min(pre, rec[i].second);
        int j = i;
        while(j < sz && rec[i].first == rec[j].first)   j++;
        pre = min(pre, rec[i].second);
        i = j;
    }
    cout << ans << '\n';
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> t;
    while(t--)  solve();
    return 0;
}