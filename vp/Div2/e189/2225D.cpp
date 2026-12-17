#include <bits/stdc++.h>
using namespace std;
#define int long long
const int MOD = 998244353;
int t, n, x;
void solve() {
    cin >> n >> x;
    int n1 = n, x1 = x;
    int l = x - 1;
    int cnt;
    while(l > 0 && l % 4 != 3)   l--;
    cnt = (l + 1) / 4 + 1;
    while(x % 4 != 3)   x++;
    while(n > 0 && n % 4 != 3)   n--;
    int ans1, cnt2;
    if(n - x < 0)   ans1 = 0;
    else {
        cnt2 = (n - x) / 4 + 1; 
        ans1 = cnt  % MOD * (cnt2 % MOD) % MOD;
    }
    l = x1 - 1;
    while(l > 0 && l % 4 != 1)   l--;
    int cnt3 = (l + 3) / 4;
    while(n1 > 0 && n1 % 4 != 1)   n1--;
    while(x1 % 4 != 1)   x1++;
    int ans2, cnt4;
    if(n1 - x1 < 0)   ans2 = 0;
    else {
        cnt4 = (n1 - x1) / 4 + 1; 
        ans2 = cnt3 % MOD * (cnt4 % MOD) % MOD;
    }
    //cout << "cnt3 = " << cnt3 << '\n';
    cout << (ans1 + ans2) % MOD << '\n';
    return;
}
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> t;
    while(t--)  solve();
    return 0;
}