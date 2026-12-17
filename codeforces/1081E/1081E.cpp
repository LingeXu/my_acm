#include <bits/stdc++.h>
using namespace std;
#define int long long
const int INF = 1e10;
int n;
vector< vector<int> > divisors;
void init(int n) {
    for(int i = 1; i <= n; i++)
        for(int j = i; j <= n; j += i)
            divisors[j].push_back(i);
}
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> n;
    vector<int> a(n / 2);
    int mx = 0;
    for(int &x : a) {
        cin >> x;
        mx = max(mx, x);
    }
    divisors.assign(mx + 1, vector<int>());
    init(mx);
    int P = 0;
    vector<int> b;
    for(int i = 0; i < n / 2; i++) {
        int fi_b = INF;
        for(int j : divisors[a[i]]) {
            if(j > a[i] / j)    break;
            int minus = j, add = a[i] / j;
            if((minus + add) % 2 == 1)  continue;
            int a = (minus + add) / 2, b = (add - minus) / 2;
            if(b * b <= P)  continue;
            fi_b = min(fi_b, b);
        }
        if(fi_b == INF) {
            cout << "No\n";
            return 0;
        }
        b.push_back(fi_b);
        P = fi_b * fi_b + a[i];
    }
    cout << "Yes\n";
    int cur = 0;
    for(int i = 0; i < b.size(); i++) {
        cout << b[i] * b[i] - cur << ' ' << a[i] << ' ';
        cur = b[i] * b[i] + a[i];
    }
    return 0;
}