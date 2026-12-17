#include <bits/stdc++.h>
using namespace std;
int n, m;
string s;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> n >> m >> s;
    vector<int> cnt(10);
    for(char c : s)
        cnt[c - '0']++;
    vector< pair<string, int> > cand;
    for(int i = 0; i <= 9; i++) {
        int need = m - cnt[i];
        if(need <= 0) {
            cout << 0 << '\n';
            cout << s;
            return 0;
        }
        string ans(n, ' ');
        vector< pair<int, int> > rec;
        for(int j = 0; j < n; j++) 
            if(s[j] - '0' != i)
                rec.push_back(make_pair(abs((s[j] - '0') - i), j));
        /*auto cmp = [&](int &x, int &y) {
            return (rec[x].first < rec[y].first) || 
            (rec[x].first == rec[y].first && s[rec[x].second] - '0' > s[rec[y].second] - '0') || 
            (rec[x].first == rec[y].first && s[rec[x].second] - '0' == s[rec[y].second] - '0' && s[rec[x].second] - '0' < i && rec[x].second > rec[y].second) ||
            (rec[x].first == rec[y].first && s[rec[x].second] - '0' == s[rec[y].second] - '0' && s[rec[x].second] - '0' > i && rec[x].second < rec[y].second);
        };*/
        auto cmp = [&](const pair<int, int> &x, const pair<int, int> &y) {
            return x.first < y.first ||
            (x.first == y.first && s[x.second] - '0' > s[y.second] - '0') ||
            (x.first == y.first && s[x.second] - '0' == s[y.second] - '0' && s[x.second] - '0' < i && x.second > y.second) ||
            (x.first == y.first && s[x.second] - '0' == s[y.second] - '0' && s[x.second] - '0' > i && x.second < y.second);
        };
        sort(rec.begin(), rec.end(), cmp);
        for(int j = 0; j < need; j++)
            ans[rec[j].second] = i + '0';
        for(int j = 0; j < n; j++)
            if(ans[j] == ' ')
                ans[j] = s[j];
        int change = 0;
        for(int j = 0; j < n; j++) 
            if(s[j] != ans[j])
                change += abs((s[j] - '0') - (ans[j] - '0'));
        cand.push_back(make_pair(ans, change));
    }
    sort(cand.begin(), cand.end(), [&](const pair<string, int> &p1, const pair<string, int> &p2){return p1.second < p2.second || (p1.second == p2.second && p1.first < p2.first);});
    /*for(auto &[str, step] : cand)
        cout << "str = " << str << ", step = " << step << '\n';*/
    auto it = cand.begin();
    cout << it->second << '\n';
    cout << it->first << '\n';
    return 0;
}