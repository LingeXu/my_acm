#include <bits/stdc++.h>
using namespace std;
int t;
string s;
void solve() {
    cin >> s;
    int cnt_a = 0, cnt_b = 0;
    for(int i = 0; i < (int)s.size() - 1; i++) {
        if(s[i] == 'a' && s[i + 1] == 'a')  cnt_a++;
        if(s[i] == 'b' && s[i + 1] == 'b')  cnt_b++;
    }
    if(cnt_a + cnt_b <= 2) {
        cout << "YES\n";
        return;
    }
    cout << "NO\n";
    return;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> t;
    while(t--)  solve();
    return 0;
}