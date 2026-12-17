#include <bits/stdc++.h>
using namespace std;
int n, m, k;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> n >> m >> k;
    bool ok = false;
    for(int i = 0; i < k; i++) {
        int x, y;
        cin >> x >> y;
        if(x <= 5 || y <= 5 || n - x <= 4 || m - y <= 4) 
            ok = true;
    }
    cout << (ok ? "YES" : "NO") << '\n';
    return 0;
}