#include <bits/stdc++.h>
using namespace std;
#define int long long
int t, n;
int CountReverse(vector<int> &a) {
    int sz = a.size();
    if(sz <= 1)
        return 0;
    int res = 0;
    vector<int> b(a.begin(), a.begin() + sz / 2), c(a.begin() + sz / 2, a.end());
    res = CountReverse(b) + CountReverse(c);
    int i = 0, j = 0;
    while(i < (int)b.size() && j < (int)c.size()) {
        if(b[i] > c[j]) {
            res += (int)b.size() - i;
            j++;
        }
        else    i++;
    }
    merge(b.begin(), b.end(), c.begin(), c.end(), a.begin());
    return res;
}
int CountBad(vector<int> &a, int x, int type) {
    int res = 0;
    int n = a.size() - 1;
    vector<int> b(n + 1), c(n + 1), d(n + 1), odd_id, even_id;
    even_id.push_back(0);
    for(int j = 1; j <= n; j++) {
        if(j % 2 == 0)  even_id.push_back(j);
        else    odd_id.push_back(j);
        if(type == 0) {
            if(a[j] < x)    b[j] = 1;
            else    b[j] = 0;
        }
        else {
            if(a[j] > x)    b[j] = 1;
            else    b[j] = 0;
        }
    }
    for(int j = 1; j <= n; j++) {
        c[j] = c[j - 1] + b[j];
        d[j] = c[j] - j / 2;
    }
    sort(odd_id.begin(), odd_id.end(), [&](int x, int y){return (d[x] < d[y] || (d[x] == d[y] && x < y));});
    sort(even_id.begin(), even_id.end(), [&](int x, int y){return (d[x] < d[y] || (d[x] == d[y] && x < y));});
    int sz_odd = odd_id.size(), sz_even = even_id.size();
    res += sz_odd * (sz_odd - 1) / 2 - CountReverse(odd_id);
    res += sz_even * (sz_even - 1) / 2 - CountReverse(even_id);
    return res;
}
void solve() {
    cin >> n;
    vector<int> a(n + 1);
    for(int i = 1; i <= n; i++)
        cin >> a[i];
    int total_even = (n / 2) * ((n + 1) / 2);
    int ans = n * (n + 1) / 2 - total_even;
    for(int i = 1; i <= 10; i++) {
        ans += total_even; 
        ans -= CountBad(a, i, 0) + CountBad(a, i, 1);
        vector<int> b(n + 1), c(n + 1), d(n + 1);
        map< int, vector<int> > mp_even, mp_odd;
        int cur = 0;
        mp_even[0].push_back(0);
        for(int j = 1; j <= n; j++) {
            c[j] = c[j - 1];
            if(a[j] < i)    b[j] = -1;
            else if(a[j] > i)   b[j] = 1;
            else {
                b[j] = 0;
                c[j]++;
            }
            d[j] = d[j - 1] + b[j];
            if(j % 2 == 0)  mp_even[d[j]].push_back(j);
            else    mp_odd[d[j]].push_back(j);
        }
        for(int j = 1; j < n; j++) {
            auto &vec = (j % 2 == 0 ? mp_odd[d[j - 1]] : mp_even[d[j - 1]]); 
            int pos = lower_bound(vec.begin(), vec.end(), j) - vec.begin();
            int l = pos, r = (int)vec.size() - 1, res = -1;
            while(l <= r) {
                int mid = (l + r) / 2;
                int idx = vec[mid];
                if(idx > j && c[idx] == c[j - 1]) {
                    res = mid;
                    l = mid + 1;
                }    
                else    r = mid - 1;
            }
            ans += max(0LL, res - pos + 1);
        }
    }

    cout << ans << '\n';
}
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> t;
    while(t--)  solve();
    return 0;
}