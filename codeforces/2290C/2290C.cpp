#include <bits/stdc++.h>
using namespace std;
int t, n;
void solve() {
    cin >> n;
    vector<int> a(n);
    map<int, int> mp;
    for(int &x : a) {
        cin >> x;
        mp[x]++;
    }
    int sz = 0;
    for(auto &[v, c] : mp)
        sz += min(c, 2);
    cout << sz << '\n';
    sort(a.begin(), a.end());
    a.erase(unique(a.begin(), a.end()), a.end());
    vector<int> f, b;
    for(int i : a) {
        f.push_back(i); 
        for(int j = 2; j <= mp[i]; j++)
            b.push_back(i);
    }
    for(int i : f)
        cout << i << ' ';
    for(int i = (int)b.size() - 1; i >= 0; i--)
        cout << b[i] << ' ';
    cout << '\n';
    return;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> t;
    while(t--)  solve();
    return 0;
}