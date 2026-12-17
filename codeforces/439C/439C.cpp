#include <bits/stdc++.h>
using namespace std;
#define int long long
int n, k, p;
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> n >> k >> p;
    vector<int> odd, even;
    for(int i = 1; i <= n; i++) {
        int x;
        cin >> x;
        if(x & 1)   odd.push_back(x);
        else    even.push_back(x);
    }
    if(k - p > (int)odd.size() || ((int)odd.size() - (k - p)) % 2 == 1) {
        cout << "NO\n";
        return 0;
    }
    if((int)even.size() + ((int)odd.size() - (k - p)) / 2 < p) {
        cout << "NO\n";
        return 0;
    }
    cout << "YES\n";
    if(p == 0) {
        int cur = 0;
        for(int i = 0; i < k - 1; i++) {
            cout << 1 << ' ' << odd[i] << '\n';
            cur++;
        }
        cout << n - k + 1;
        for(int i : even)
            cout << ' ' << i;
        for(int i = cur; i < (int)odd.size(); i++)
            cout << ' ' << odd[i];
        return 0;
    }
    for(int i = 0; i < k - p; i++) 
        cout << 1 << ' ' << odd[i] << '\n';
    int need = p;
    int cur1 = 0;
    for(int i = 0; i < min((int)even.size(), need - 1); i++) {
        cout << 1 << ' ' << even[i] << '\n';
        cur1++;
    }
    need -= min((int)even.size(), need - 1);
    int cur2 = k - p;
    while(need > 1) {
        cout << 2 << ' ' << odd[cur2] << ' ' << odd[cur2 + 1] << '\n';
        cur2 += 2;
        need--;
    }
    cout << (int)odd.size() - cur2 + (int)even.size() - cur1;
    for(int i = cur2; i < (int)odd.size(); i++)
        cout << ' ' << odd[i];
    for(int i = cur1; i < (int)even.size(); i++)
        cout << ' ' << even[i];
    cout << '\n';
    return 0;
}