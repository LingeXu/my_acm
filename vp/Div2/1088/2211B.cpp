#include <bits/stdc++.h>
using namespace std;
const int MOD = 676767677;
vector<char> is_prime(400005, 1);
vector<int> primes;
vector<int> spf(400005);
void euler_sieve(int n) {
    for(int i = 2; i <= n; i++) {
        if(is_prime[i] == 1) {
            primes.push_back(i);
            spf[i] = i;
        }
        for(int j : primes) {
            if(i * j > n)   break;
            is_prime[i * j] = 0;
            spf[i * j] = j;
            if(i % j == 0)  break;
        }
    }
}
int t, x, y;
void solve() {
    cin >> x >> y;
    
    if(x == y) {
        cout << 1 << '\n';
        for(int i = 1; i <= x; i++) {
            cout << 1 << ' ';
        }

        for(int i = 1; i <= x; i++) {
            cout << -1 << ' ';
        }
        cout << '\n';
        return;
    }
    int diff = abs(x - y);

    //cout << "diff = " << diff << '\n';

    int ans = 1;
    while(diff > 1) {
        int cur = spf[diff], cnt = 0;
        while(diff % cur == 0) {
            diff /= cur;
            cnt++;
        }
        ans = ans * (cnt + 1) % MOD;
    }
    cout << ans << '\n';
    if(x > y) {

        
        for(int i = 1; i <= y; i++)
            cout << -1 << ' ';
        for(int i = 1; i <= x; i++)
            cout << 1 << ' ';
        cout << '\n';
        return;
    }
    else {
        
        for(int i = 1; i <= x; i++)
            cout << 1 << ' ';
        for(int i = 1; i <= y; i++)
            cout << -1 << ' ';
        cout << '\n';
        return;
    }
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    euler_sieve(400000);
    cin >> t;
    while(t--)  solve();
    return 0;
}