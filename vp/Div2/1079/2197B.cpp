#include <bits/stdc++.h>
using namespace std;
int t, n;
void solve() {
    cin >> n;
    vector<int> a(n), b(n), pos(n + 1), appear(n + 1);
    for(int i = 0; i < n; i++) {
        cin >> a[i];
        pos[a[i]] = i;
    }      
    for(int &x : b)
        cin >> x;
    vector<int> ans;
    for(int i = 0; i < n; ) {
        int j = i;
        appear[b[i]]++;
        if(appear[b[i]] > 1) {
            cout << "NO\n";
            return;
        }
        ans.push_back(pos[b[i]]);
        while(j < n && b[j] == b[i])    j++;
        i = j;
    }
    cout << ((is_sorted(ans.begin(), ans.end()) == true) ? "YES" : "NO") << '\n';
    return;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> t;
    while(t--)  solve();
    return 0;
}