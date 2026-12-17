#include <bits/stdc++.h>
using namespace std;
int t, n, k;
void solve() {
    cin >> n >> k;
    vector<int> a(n), b(n);
    for(int &x : a)
        cin >> x;
    for(int &x : b) 
        cin >> x;
    for(int i = 0; i < k; i++) {
        bool same = true;
        for(int j = i; j < n; j += k) {
            if(a[j] != a[i]) {
                same = false;
                break;
            }
        }
        if(same) {
            int val = -1;
            for(int j = i; j < n; j += k) {
                if(b[j] != -1) {
                    val = b[j];
                    break;
                }
            }
            if(val != -1) {
                for(int j = i; j < n; j += k) {
                    if(b[j] != -1 && b[j] != val) {
                        cout << "NO\n";
                        return;
                    }
                    b[j] = val;
                }
            }
        }
        else {
            for(int j = i; j < n; j += k) {
                if(b[j] != -1 && b[j] != a[j]) {
                    cout << "NO\n";
                    return;
                }
                b[j] = a[j];
            }
        }
    }
    vector<int> need(n + 1);
    for(int i = 0; i < k; i++) {
        need[a[i]]++;
        if(b[i] != -1)
            need[b[i]]--;
    }
    for(int i = 1; i <= n; i++) {
        if(need[i] < 0) {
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