#include <bits/stdc++.h>
using namespace std;
int t, n;
struct Node {
    int x, y, id;
};
void solve() {
    cin >> n;
    vector< Node > rec;
    for(int i = 1; i <= n; i++) {
        int x, y;
        cin >> x >> y;
        rec.push_back({x, y, i});
    }
    sort(rec.begin(), rec.end(), [&](auto &a, auto &b){return a.x < b.x || (a.x == b.x && a.y < b.y);});   
    vector< Node > ans1(rec.begin(), rec.begin() + n / 2);
    vector< Node > ans2(rec.begin() + n / 2, rec.end());
    sort(ans1.begin(), ans1.end(), [&](const auto &a, const auto &b){return a.y < b.y;});
    sort(ans2.begin(), ans2.end(), [&](const auto &a, const auto &b){return a.y > b.y;});
    for(int i = 0; i < n / 2; i++) 
        cout << ans1[i].id << ' ' << ans2[i].id << '\n';
    return;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> t;
    while(t--)  solve();
    return 0;
}