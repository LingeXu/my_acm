#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll INF = (1LL << 62);
int t, a, b;
vector<char> isprime(100001, 1);
vector<int> p;
void sieve(int n) {
    for(int i = 2; i <= n; i++) {
        if(isprime[i])  p.push_back(i);
        for(int num : p) {
            if(i * num > n)
                break;
            isprime[i * num] = 0;
            if(i % num == 0)    break;
        }
    }
}
ll qpow(ll a, ll p) {
    ll res = 1, base = a;
    while(p) {
        if(p & 1)   res *= base;
        p >>= 1;
        base *= base;
    }
    return res;
}
void solve() {
    cin >> a >> b;
    if(a == b) {
        cout << -1 << '\n';
        return;
    }
    ll ans = INF;
    for(int i : p) {
        //cout << "a = " << a << ", b = " << b << '\n';
        int cnt_a = 0, cnt_b = 0;
        while(a % i == 0) {
            a /= i;
            cnt_a++;
        }
        while(b % i == 0) {
            b /= i;
            cnt_b++;
        }
        if(min(cnt_a, cnt_b) == 0 && max(cnt_a, cnt_b) > 0) {
            ans = min(ans, (ll)i);
            break;
        }
        if(cnt_a != cnt_b)  ans = min(ans, qpow(i, min(cnt_a, cnt_b) + 1));
    }
    if(min(a, b) > 1)   ans = min(ans, (ll)min(a, b));
    else if(min(a, b) == 1 && max(a, b) > 1)
        ans = min(ans, (ll)max(a, b));
    cout << ans << '\n';
    return;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    sieve(100000);
    cin >> t;
    while(t--)  solve();
    return 0;
}