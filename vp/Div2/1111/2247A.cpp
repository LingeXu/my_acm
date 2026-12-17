#include <bits/stdc++.h>
using namespace std;
int t, n;
void solve() {
    int sum = 0;
    cin >> n;
    for(int i = 0; i < n; i++) {
        int x;
        cin >> x;
        sum += x;
    }
    if(abs(sum) % 4 == 0) {
        cout << "YES\n";
    }
    else {
        cout << "NO\n";
        
    }
    return;
}
int main() {
    cin >> t;
    while(t--)  solve();
    return 0;
}