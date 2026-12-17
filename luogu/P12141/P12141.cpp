#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int m;
    cin >> m;
    for(int i = 0; i < m; i++) {
        int n, k;
        cin >> n >> k;
        int idx = (1LL << (n - 1)) + k - 1;
        if(__builtin_popcount(idx) & 1) cout << "RED\n";
        else    cout << "BLACK\n";
    }
    return 0;
}