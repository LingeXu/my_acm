#include <bits/stdc++.h>
using namespace std;
#define int long long
const int MOD = 1e9 + 7;
int n, m;
string p;
int qmod(int a, int p) {
    int base = a % MOD, res = 1;
    while(p) {
        if(p & 1)   res = res * base % MOD;
        p >>= 1;
        base = base * base % MOD;
    }
    return res;
}
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> n >> m >> p;
    int sz = p.size();
    vector<int> z(sz, 0);
    z[0] = sz;
    for(int i = 1, l = 0, r = 0; i < sz; i++) {
        if(i < r)   z[i] = min(z[i - l], r - i);
        while(i + z[i] < sz && p[i + z[i]] == p[z[i]])  z[i]++;
        if(i + z[i] > r) {
            l = i;
            r = i + z[i];
        }
    }
    vector<char> ok(sz, 0);
    for(int i = 0; i < sz; i++)
        if(z[i] == sz - i)
            ok[i] = 1;
    vector<int> q(m);
    for(int &x : q)
        cin >> x;
    sort(q.begin(), q.end());
    q.erase(unique(q.begin(), q.end()), q.end());
    int pre = 0, cnt = 0;
    for(int i = 0; i < q.size(); i++) {
        if(q[i] <= pre) {
            if(ok[sz - (pre - q[i] + 1)] == 0) {
                cout << 0 << '\n';
                return 0;
            }
        }
        else    cnt += q[i] - pre - 1;
        pre = q[i] + sz - 1;
    }
    cnt += n - pre;
    cout << qmod(26, cnt) << '\n';
    return 0;
}