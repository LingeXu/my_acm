#include <bits/stdc++.h>
using namespace std;
int t, n;
void solve() {
    cin >> n;
    int ans = 0, d = 1;
    for(int i = 2; i <= n; i++) {
        cout << "? " << 1 << ' ' << i << ' ' << ans + 1 << endl;
        int resp;
        cin >> resp;
        if(resp == 0)   continue;
        d = i;
        for(int j = ans + 2; j <= n; j++) {
            cout << "? " << 1 << ' ' << i << ' ' << j << endl;
            int resp;
            cin >> resp;
            if(resp == 0) {
                ans = j - 1;
                break;
            }
        }
    }
    int d2 = 1;
    for(int i = 2; i <= n; i++) {
        if(i == d)  continue;
        cout << "? " << d << ' ' << i << ' ' << ans + 1 << endl;
        int resp;
        cin >> resp;
        if(resp == 0)   continue;
        d2 = i;
        for(int j = ans + 2; j <= n; j++) {
            cout << "? " << d << ' ' << d2 << ' ' << j << endl;
            int resp;
            cin >> resp;
            if(resp == 0) {
                ans = j - 1;
                break;
            }
        }
    }
    cout << "! " << d << ' ' << d2 << ' ' << ans << endl;
    return;
}
int main() {
    cin >> t;
    while(t--)  solve();
    return 0;
}