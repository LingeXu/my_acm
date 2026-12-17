#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;
typedef long long ll;
int n, m;
mt19937_64 rng(time(0));
vector<ull> rnd;
ll cnt(vector<ull> &a) {
    int sz = a.size();
    sort(a.begin(), a.end());
    ll res = 0;
    for(int i = 0; i < sz; ) {
        int j = i; 
        while(j < sz && a[i] == a[j])   j++;
        res += 1LL * (j - i) * (j - i - 1) / 2;
        i = j;
    }
    return res;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> n >> m;
    vector<string> s(n);
    for(string &str : s)
        cin >> str;
    rnd.resize(m + 1);
    for(int i = 0; i <= m; i++)
        rnd[i] = rng();
    shuffle(rnd.begin(), rnd.end(), rng);
    vector< vector<int> > diff(n, vector<int>(m + 1));
    for(int i = 0; i < n; i++) {
        diff[i][0] = s[i][0] - '0';
        for(int j = 1; j < m; j++)
            diff[i][j] = (s[i][j - 1] - '0') ^ (s[i][j] - '0');
        diff[i][m] = s[i][m - 1]- '0';
    } 
    vector<ull> h(n), nh;
    for(int i = 0; i < n; i++) {
        ull hash = 0;
        for(int j = 0; j <= m; j++) 
            if(diff[i][j] == 1)
                hash ^= rnd[j];
        h[i] = hash;
        for(int j = 0; j <= m; j++)
            nh.push_back(hash ^ rnd[j]);
    }
    ll ans = (cnt(nh) - 1LL * (m + 1) * cnt(h)) / 2;
    cout << ans << '\n';
    return 0;
}