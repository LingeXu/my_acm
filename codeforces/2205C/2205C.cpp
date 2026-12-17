#include <bits/stdc++.h>
using namespace std;
int t, n;
void solve() {
    cin >> n;
    vector< vector<int> > a(n + 1, vector<int>());
    for(int i = 1; i <= n; i++) {
        int l;
        cin >> l;
        vector<int> b;
        for(int j = 1; j <= l; j++) {
            int x;
            cin >> x;
            b.push_back(x);
        }
        for(int j = l - 1; j >= 0; j--) 
            if(find(a[i].begin(), a[i].end(), b[j]) == a[i].end()) 
                a[i].push_back(b[j]);
    }
    vector<int> used(n + 1, 0);
    for(int i = 1; i <= n; i++) {
        int best = -1;
        for(int j = 1; j <= n; j++) {
            if(used[j] == 1)    continue;
            if(best == -1 || (best != -1 && a[j] < a[best]))    best = j;
        }
        for(int x : a[best])
            cout << x << ' ';
        used[best] = 1;
        for(int j = 1; j <= n; j++) {
            if(used[j] == 1)    continue;
            for(int x : a[best]) {
                auto it = find(a[j].begin(), a[j].end(), x);
                if(it != a[j].end())
                    a[j].erase(it);
            }
        }
    }
    cout << '\n';
    return;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> t;
    while(t--)  solve();
    return 0;
}