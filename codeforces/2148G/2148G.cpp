#include <bits/stdc++.h>
using namespace std;
#define int long long
int t, n;
vector<char> is_prime(200001, 1);
vector<int> primes;
vector<int> spf(200001);
void sieve(int n) {
    for(int i = 2; i <= n; i++) {
        if(is_prime[i] == 1) {
            primes.push_back(i);
            spf[i] = i;
        }
        for(int num : primes) {
            if(num * i > n) break;
            spf[i * num] = num;
            is_prime[i * num] = 0;
            if(i % num == 0)    break;
        }
    }
}
void solve() {
    cin >> n;
    vector<int> a(n);
    for(int &x : a)
        cin >> x;
    vector<int> mn(n + 1, LLONG_MAX), c(n + 1), cand(n + 1);
    set<int> active;
    int ans = 0;
    for(int i = 0; i < n; i++) {
        int tmp = a[i];
        while(tmp > 1) {
            int fac = spf[tmp], cnt = 0;
            while(tmp % fac == 0) {
                tmp /= fac;
                cnt++;
            }
            if(i == 0) {
                mn[fac] = cnt;
                c[fac] = 1;
                cand[fac] = 0;
                active.insert(fac);
                continue;
            }
            if(active.find(fac) == active.end()) 
                cand[fac]++;    
            else {
                if(cnt < mn[fac]) {
                    mn[fac] = cnt;
                    c[fac] = 1;
                }
                else if(cnt == mn[fac]) 
                    c[fac]++;
                cand[fac] = i + 1 - c[fac];
            }
            ans = max(ans, cand[fac]);
        }
        for(auto it = active.begin(); it != active.end(); ) {
            if(a[i] % *it != 0) {
                ans = i;
                mn[*it] = 0;
                c[*it] = 1;
                cand[*it] = i;
                it = active.erase(it);
            }
            else    it++;
        }
        cout << ans << ' ';
    }
    cout << '\n';
    return;
}
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    sieve(200000);
    cin >> t;
    while(t--)  solve();
    return 0;
}