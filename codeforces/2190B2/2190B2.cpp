#include <bits/stdc++.h>
using namespace std;
#define int long long
const int MOD = 998244353;
int t, n;
string s;
/*int fac[101];
void init() {
    fac[0] = 1;
    for(int i = 1; i <= 100; i++)
        fac[i] = fac[i - 1] * i % MOD;
}
int quick_pow(int a, int p) {
    int base = a % MOD, res = 1;
    while(p) {
        if(p & 1)   res = res * base % MOD;
        p >>= 1;
        base = base * base % MOD;
    }
    return res;
}
int inv(int x) {
    return quick_pow(x, MOD - 2);
}
int C(int n, int m) {
    if(n < m || m < 0)   return 0;
    return fac[n] * inv(fac[n - m]) % MOD * inv(fac[m]) % MOD;
}*/
void solve() {
    cin >> n >> s;
    vector<int> cnt(n + 1), length_sum(n + 1);
    cnt[0] = 1;
    for(int i = 0; i < n; i++) {
        vector<int> ncnt(cnt.begin(), cnt.end()), nlength_sum(length_sum.begin(), length_sum.end());
        for(int j = 0; j <= n; j++) {
            if(cnt[j] == 0)
                continue;
            if(s[i] == '(') {
                ncnt[j + 1] = (ncnt[j + 1] + cnt[j]) % MOD;
                nlength_sum[j + 1] = (nlength_sum[j + 1] + length_sum[j] + cnt[j]) % MOD;
            }
            else if(s[i] == ')' && j - 1 >= 0) {
                ncnt[j - 1] = (ncnt[j - 1] + cnt[j]) % MOD;
                nlength_sum[j - 1] = (nlength_sum[j - 1] + length_sum[j] + cnt[j]) % MOD;
            }
        }
        cnt = ncnt;
        length_sum = nlength_sum;
    }
    int A = ((length_sum[0] - 2 * (cnt[0] - 1)) % MOD + MOD) % MOD, B = 0;

    //cout << "A = " << A << '\n';

    for(int h = 1; 2 * h <= n; h++) {
        for(int l = 0; l < h; l++) {
            string p;
            p.append(h - 1, '(');
            p.append(l, ')');
            p.append(1, '(');
            p.append(h - l, ')');
            vector<int> dp(2 * h + 1);
            dp[0] = 1;
            for(char c : s) {
                for(int i = 2 * h; i >= 0; i--) {
                    if(dp[i] == 0)  continue;
                    if(c == p[i])   dp[i + 1] = (dp[i + 1] + dp[i]) % MOD;
                }
            }
            B = (B + (2 * h - 2) * dp[2 * h] % MOD) % MOD;
        }
    }
    cout << (A - B + MOD) % MOD<< '\n';
}
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    //init();
    cin >> t;
    while(t--)  solve();
    return 0;
}