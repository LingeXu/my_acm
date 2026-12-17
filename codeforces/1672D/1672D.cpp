#include <bits/stdc++.h>
using namespace std;
int t, n;
void solve() {
    cin >> n;
    vector<int> a(n), b(n);
    for(int &x : a) 
        cin >> x;
    for(int &x : b) 
        cin >> x; 
    int i = n - 1, j = n - 1;
    vector<int> cnt(n + 1, 0);
    while(i >= 0 && j >= 0) {
        while(j >= 1 && b[j] == b[j - 1]) {
            cnt[b[j]]++;
            j--;
        }
        if(a[i] == b[j]) {
            i--;
            j--;
            continue;
        }
        if(--cnt[a[i]] < 0) {
            cout << "NO\n";
            return;
        }
        i--;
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