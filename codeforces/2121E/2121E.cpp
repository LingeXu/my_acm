#include <bits/stdc++.h>
using namespace std;
int t;
string a, b;
void solve() {
    cin >> a >> b;
    int ans = 0, idx = (int)a.size();
    for(int i = 0; i < (int)a.size(); i++) {
        if(a[i] == b[i])    ans += 2;
        else {
            idx = i;
            break;
        }
    }
    if(idx == (int)a.size() || b[idx] - a[idx] != 1)    cout << ans << '\n';
    else {
        ans++;
        for(int i = idx + 1; i < (int)a.size(); i++) {
            if(a[i] == '9' && b[i] == '0')
                ans++;
            else    break;
        }
        cout << ans << '\n';
    }
    return;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> t;
    while(t--)  solve();
    return 0;
}