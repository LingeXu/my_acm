#include <bits/stdc++.h>
using namespace std;
const int FIG = 1e8;
int n;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> n;
    vector<int> l(n), r(n);
    for(int i = 0; i < n; i++) 
        cin >> l[i] >> r[i];
    vector<int> ord(n);
    iota(ord.begin(), ord.end(), 0);
    auto cmp = [&](int &x, int &y) {
        return r[x] < r[y] || (r[x] == r[y] && l[x] < l[y]);
    };
    sort(ord.begin(), ord.end(), cmp);
    set<int> used;
    vector<int> ans(n);
    for(int i = 0; i < n; i++) {
        int L = l[ord[i]];
        while(used.find(L) != used.end())   L++;
        used.insert(L);
        ans[ord[i]] = L;
    }
    for(int i : ans)
        cout << i << ' ';
    return 0;
}