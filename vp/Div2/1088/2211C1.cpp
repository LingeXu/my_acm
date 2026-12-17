#include <bits/stdc++.h>
using namespace std;
int t, n, k;
void solve() {
    cin >> n >> k;
    vector<int> a(n), b(n);
    for(int &x : a)
        cin >> x;
    vector<int> cnt(n + 1);
    bool no = false;
    for(int &x : b) {
        cin >> x;

        if(x != -1 && ++cnt[x] > 1) {
            no = true;
        }
    }
    if(no) {
        cout << "NO\n";
        return;
    }
    if(k <= (n + 1) / 2) {
        for(int i = 0; i < n; i++) {
            if(b[i] != -1 && b[i] != a[i]) {
                cout << "NO\n";
                return;
            }
        }
        cout << "YES\n";
        return;
    }
    int ok = n - (n - k) * 2;
    int st = (n - ok) / 2, ed = st + ok - 1;
    //cout << ok << '\n';
    vector<char> rec(n + 1, 0);
    for(int i = st; i <= ed; i++)
        rec[a[i]] = 1;
    for(int i = 0; i < st; i++) {
        if(b[i] != -1 && a[i] != b[i]) {
            cout << "NO\n";
            return;
        }
    }
    for(int i = ed + 1; i < n; i++) {
        if( b[i] != -1 && a[i] != b[i]) {
            cout << "NO\n";
            return;
        }
    }
    for(int i = st; i <= ed; i++) {
        if(b[i] != -1 && rec[b[i]] == 0) {
            cout << "NO\n";
            return;
        }
    }
    cout << "YES\n";
    return;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> t;
    while(t--)  solve();
    return 0;
}