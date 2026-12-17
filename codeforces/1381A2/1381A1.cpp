#include <bits/stdc++.h>
using namespace std;
int t, n;
string a, b;
void solve() {
    cin >> n >> a >> b;
    vector<int> ans1, ans2;
    for(int i = 0; i < n; ) {
        int j = i;
        while(j < n && a[j] == a[i])    j++;
        if(j == n) {
            if(a.back() == '1')
                ans1.push_back(n);
            break;
        }
        ans1.push_back(j);
        i = j;
    }
    for(int i = 0; i < n; ) {
        int j = i;
        while(j < n && b[j] == b[i])    j++;
        if(j == n) {
            if(b.back() == '1')
                ans2.push_back(n);
            break;
        }
        ans2.push_back(j);
        i = j;
    }
    cout << (int)ans1.size() + (int)ans2.size() << ' ';
    for(int i : ans1)
        cout << i << ' ';
    for(int i = ans2.size() - 1; i >= 0; i--)
        cout << ans2[i] << ' ';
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