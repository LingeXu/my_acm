#include <bits/stdc++.h>
using namespace std;
int t, n;
vector<char> is_prime(1000001, 1);
vector<int> primes, spf(1000001);
void sieve(int n) {
    for(int i = 2; i <= n; i++) {
        if(is_prime[i] == 1) {
            primes.push_back(i);
            spf[i] = i;
        }
        for(int num : primes) {
            if(i * num > n) 
                break;
            is_prime[i * num] = 0;
            spf[i * num] = num;
            if(i % num == 0)    break;
        }
    }
}
void solve() {
    cin >> n;
    vector<int> a(n);
    for(int &x : a)
        cin >> x;
    bool ok = true;
    for(int i = 0; i < n - 1; i++) {
        if(a[i] > a[i + 1]) {
            ok = false;
            break;
        }
    }
    if(ok) {
        cout << "Bob\n";
        return;
    }
    for(int i = 0; i < n; i++) {
        int fac = spf[a[i]];
        if(a[i] == 1)   continue;
        while(a[i] % fac == 0) 
            a[i] /= fac;
        if(a[i] != 1) {
            cout << "Alice\n";
            return;
        }
        a[i] = fac;
    }
    ok = true;
    for(int i = 0; i < n - 1; i++) {
        if(a[i] > a[i + 1]) {
            ok = false;
            break;
        }
    }
    if(ok) {
        cout << "Bob\n";
        return;
    }
    cout << "Alice\n";
    return;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    sieve(1000000);
    cin >> t;
    while(t--)  solve();
    return 0;
}