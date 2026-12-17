#include <bits/stdc++.h>
using namespace std;
const int INF = 1e9;
int t;
int main() {
    cin >> t;
    while(t--) {
        int n;
        cin >> n;
        int ans = INF;
        for(int i = 0; i < n; i++) {
            int x;
            cin >> x;
            if(x % 3 != 2)
                ans = min(ans, x);
        }
        cout << ((ans == INF) ? -1 : ans) << '\n';
    }
}