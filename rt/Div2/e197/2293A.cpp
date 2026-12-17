#include <bits/stdc++.h>
using namespace std;
int t, n;
string s;
void solve() {
    cin >> n >> s;
    int ans = 0;
    for(int i = 0; i < n + 1;) {
        int j = i;
        
        while(j < n + 1 && s[j] == s[i])    j++;
        if(j - i >= 2)  ans++;
        i = j;
    }
    cout << ans << '\n';
    return;
}
int main() {
    cin >> t;
    while(t--)  solve();
    return 0;
}