#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int t, n;
vector<int> primes, spf(1000001);
vector<char> is_prime(1000001, 1);
void euler_sieve(int n) {
    for(int i = 2; i <= n; i++) {
        if(is_prime[i] == 1) {
            primes.push_back(i);
            spf[i] = i;
        }
        for(int p : primes) {
            if(i * p > n)   break;
            is_prime[i * p] = 0;
            spf[i * p] = p;
            if(i % p == 0)  break;
        }
    }
}
void solve() {
    cin >> n;
    vector<int> a(n);
    vector< vector<int> > b(n, vector<int>());
    map< vector<int>, int > mp;
    for(int &x : a)
        cin >> x;
    for(int i = 0; i < n; i++) {
        while(a[i] > 1) {
            int cur = spf[a[i]], cnt = 0;
            while(a[i] % cur == 0) {
                a[i] /= cur;
                cnt++;
            }
            if(cnt & 1)
                b[i].push_back(cur);
        }
        sort(b[i].begin(), b[i].end());
        mp[b[i]]++;
    }
    ll ans = 0;
    set<int> s;
    for(int i = 0; i < n; i++) {
        for(int p : b[i]) {
            auto it = s.find(p);
            if(it == s.end())   s.insert(p);
            else    s.erase(it);
        }
        if((int)s.size() > 7)   continue;
        vector<int> vec(s.begin(), s.end());
        ans += 1LL * mp[vec];
    }
    cout << ans << '\n';
    return;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    euler_sieve(1000000);
    cin >> t;
    while(t--)  solve();
    return 0;
}