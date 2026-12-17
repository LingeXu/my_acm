#include <bits/stdc++.h>
using namespace std;
#define int long long
int t, n;
void solve() {
    cin >> n;
    vector<int> a(n);
    map< int, vector<int> > mp;
    for(int i = 0; i < n; i++) {
        cin >> a[i];
        mp[a[i]].push_back(i);
    }
    int tp1 = 0, tp2 = 0;
    int sq = sqrt(n - 1) + 1;
    for(int i = 0; i < n; i++) {
        if(a[i] >= sq) {
            for(int j = i + a[i]; j < n; j += a[i])
                if(a[i] * a[j] == j - i) 
                    tp2++;  
            for(int j = i - a[i]; j >= 0; j -= a[i])
                if(a[i] * a[j] == i - j)
                    tp2++;
        }
        else {
            for(int x = 1; x < sq; x++) {
                int p = i + a[i] * x;
                if(p < n && a[p] == x)
                    tp1++;
            }
        }
    }
    //cout << "tp1 = " << tp1 << ", tp2 = " << tp2 << '\n';
    cout << tp1 + tp2 << '\n';
    return;
}
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    cin >> t;
    while(t--)  solve();
    return 0;
}