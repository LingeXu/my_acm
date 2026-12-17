#include <bits/stdc++.h>
using namespace std;
#define int long long
int n, m;
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> n >> m;
    map< int, vector<int> > mp;
    vector<int> a(n), cnt(m);
    for(int i = 0; i < n; i++) {
        cin >> a[i];
        cnt[a[i] % m]++;
        mp[a[i] % m].push_back(i);
    }
    set<int> s;
    for(int i = 0; i < m; i++)
        if(cnt[i] < n / m)
            s.insert(i);
    int op_cnt = 0;
    for(int i = 0; i < n; i++) {
        if(cnt[a[i] % m] > n / m) {
            auto it = s.upper_bound(a[i] % m);
            if(it == s.end())   it = s.begin();
            cnt[a[i] % m]--;
            int step = ((*it - a[i] % m) % m + m) % m;
            op_cnt += step;
            a[i] += step;
            cnt[a[i] % m]++;
            if(cnt[a[i] % m] == n / m)  s.erase(a[i] % m);
        }
    }
    cout << op_cnt << '\n';
    for(int i = 0; i < n; i++)
        cout << a[i] << ' ';
    return 0;
}